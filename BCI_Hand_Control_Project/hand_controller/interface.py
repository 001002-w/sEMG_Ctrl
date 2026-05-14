"""Controller interface shared by mock and future hardware adapters."""

from __future__ import annotations

from typing import Protocol

from .commands import CommandParameter, HandCommand, HandCommandRequest


class HandController(Protocol):
    """Common interface for robotic hand controllers."""

    @property
    def connected(self) -> bool:
        """Return whether the controller is ready to accept commands."""

    def connect(self) -> None:
        """Prepare the controller for command transmission."""

    def disconnect(self) -> None:
        """Close the controller connection."""

    def send_command(
        self,
        command: HandCommandRequest | HandCommand | str,
        **parameters: CommandParameter,
    ) -> HandCommandRequest:
        """Send a command after safety validation."""

    def emergency_stop(self) -> HandCommandRequest:
        """Send a stop command and enter emergency-stop state."""
