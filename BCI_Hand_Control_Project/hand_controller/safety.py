"""Safety checks for robotic hand commands."""

from __future__ import annotations

from dataclasses import dataclass
from time import monotonic
from typing import Callable

from .commands import HandCommand, HandCommandRequest


class SafetyError(RuntimeError):
    """Raised when a hand command is rejected by the safety layer."""


@dataclass(frozen=True)
class CommandSafetyConfig:
    """Configurable safety parameters for robotic hand commands."""

    command_cooldown_seconds: float = 0.5


class CommandSafetyLayer:
    """Validate commands before they reach any controller transport."""

    _COOLDOWN_EXEMPT_COMMANDS = {HandCommand.STOP, HandCommand.RESET}

    def __init__(
        self,
        config: CommandSafetyConfig | None = None,
        clock: Callable[[], float] | None = None,
    ) -> None:
        self._config = config or CommandSafetyConfig()
        self._clock = clock or monotonic
        self._last_command_time: float | None = None
        self._emergency_stopped = False

    @property
    def emergency_stopped(self) -> bool:
        """Return whether normal commands are blocked by emergency stop."""

        return self._emergency_stopped

    def trigger_emergency_stop(self) -> None:
        """Block normal commands until a reset command is authorized."""

        self._emergency_stopped = True

    def clear_emergency_stop(self) -> None:
        """Allow normal commands again."""

        self._emergency_stopped = False

    def authorize(self, request: HandCommandRequest) -> HandCommandRequest:
        """Return the request if it is safe, otherwise raise SafetyError."""

        now = self._clock()
        self._validate_emergency_state(request)
        self._validate_cooldown(request, now)
        self._validate_parameters(request)

        if request.command == HandCommand.RESET:
            self.clear_emergency_stop()

        if request.command not in self._COOLDOWN_EXEMPT_COMMANDS:
            self._last_command_time = now

        return request

    def _validate_emergency_state(self, request: HandCommandRequest) -> None:
        if not self._emergency_stopped:
            return

        if request.command not in {HandCommand.STOP, HandCommand.RESET}:
            raise SafetyError(
                "Emergency stop is active. Send RESET before normal commands."
            )

    def _validate_cooldown(self, request: HandCommandRequest, now: float) -> None:
        if request.command in self._COOLDOWN_EXEMPT_COMMANDS:
            return

        if self._last_command_time is None:
            return

        elapsed = now - self._last_command_time
        cooldown = self._config.command_cooldown_seconds
        if elapsed < cooldown:
            raise SafetyError(
                f"Command cooldown active: wait {cooldown - elapsed:.3f} seconds."
            )

    def _validate_parameters(self, request: HandCommandRequest) -> None:
        if request.command != HandCommand.MOVE_FINGER:
            return

        if "finger" not in request.parameters:
            raise SafetyError("MOVE_FINGER requires a 'finger' parameter.")

        position = request.parameters.get("position")
        if not isinstance(position, (int, float)):
            raise SafetyError("MOVE_FINGER requires a numeric 'position' parameter.")

        if not 0.0 <= float(position) <= 1.0:
            raise SafetyError("MOVE_FINGER position must be between 0.0 and 1.0.")
