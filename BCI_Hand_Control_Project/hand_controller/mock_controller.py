"""Mock robotic hand controller for development without hardware."""

from __future__ import annotations

from dataclasses import dataclass
from time import monotonic
from typing import Callable

from .commands import CommandParameter, HandCommand, HandCommandRequest
from .safety import CommandSafetyLayer


@dataclass(frozen=True)
class CommandRecord:
    """A command accepted by the mock controller."""

    request: HandCommandRequest
    timestamp: float


class MockHandController:
    """In-memory hand controller used before real hardware is available."""

    def __init__(
        self,
        safety_layer: CommandSafetyLayer | None = None,
        clock: Callable[[], float] | None = None,
    ) -> None:
        self._clock = clock or monotonic
        self._safety_layer = safety_layer or CommandSafetyLayer(clock=self._clock)
        self._connected = False
        self._history: list[CommandRecord] = []

    @property
    def connected(self) -> bool:
        """Return whether the mock controller accepts commands."""

        return self._connected

    @property
    def emergency_stopped(self) -> bool:
        """Return whether emergency-stop state is active."""

        return self._safety_layer.emergency_stopped

    def connect(self) -> None:
        """Mark the mock controller as connected."""

        self._connected = True

    def disconnect(self) -> None:
        """Mark the mock controller as disconnected."""

        self._connected = False

    def send_command(
        self,
        command: HandCommandRequest | HandCommand | str,
        **parameters: CommandParameter,
    ) -> HandCommandRequest:
        """Validate and record a command without sending it to hardware."""

        self._ensure_connected()
        request = self._coerce_request(command, parameters)
        authorized_request = self._safety_layer.authorize(request)
        self._history.append(
            CommandRecord(request=authorized_request, timestamp=self._clock())
        )
        return authorized_request

    def emergency_stop(self) -> HandCommandRequest:
        """Enter emergency-stop state and record a STOP command."""

        self._ensure_connected()
        self._safety_layer.trigger_emergency_stop()
        return self.send_command(HandCommand.STOP)

    def reset(self) -> HandCommandRequest:
        """Send RESET to leave emergency-stop state."""

        return self.send_command(HandCommand.RESET)

    def command_history(self) -> tuple[CommandRecord, ...]:
        """Return accepted commands in send order."""

        return tuple(self._history)

    def _ensure_connected(self) -> None:
        if not self._connected:
            raise ConnectionError("Hand controller is not connected.")

    @staticmethod
    def _coerce_request(
        command: HandCommandRequest | HandCommand | str,
        parameters: dict[str, CommandParameter],
    ) -> HandCommandRequest:
        if isinstance(command, HandCommandRequest):
            if parameters:
                raise ValueError("Parameters cannot be added to an existing request.")
            return command

        return HandCommandRequest.create(command, **parameters)
