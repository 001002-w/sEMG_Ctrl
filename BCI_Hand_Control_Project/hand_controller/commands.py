"""Standard command objects for robotic hand control."""

from __future__ import annotations

from dataclasses import dataclass, field
from enum import Enum
from types import MappingProxyType
from typing import Mapping


CommandParameter = str | int | float | bool


class HandCommand(str, Enum):
    """Commands supported by the robotic hand command interface."""

    OPEN_HAND = "OPEN_HAND"
    CLOSE_HAND = "CLOSE_HAND"
    PINCH = "PINCH"
    STOP = "STOP"
    RESET = "RESET"
    MOVE_FINGER = "MOVE_FINGER"


@dataclass(frozen=True)
class HandCommandRequest:
    """A command plus optional parameters to send through the safety layer."""

    command: HandCommand | str
    parameters: Mapping[str, CommandParameter] = field(default_factory=dict)

    def __post_init__(self) -> None:
        command = self.command
        if not isinstance(command, HandCommand):
            command = HandCommand(command)

        object.__setattr__(self, "command", command)
        object.__setattr__(self, "parameters", MappingProxyType(dict(self.parameters)))

    @classmethod
    def create(
        cls,
        command: HandCommand | str,
        **parameters: CommandParameter,
    ) -> "HandCommandRequest":
        """Create a command request from a command name and keyword parameters."""

        return cls(command=command, parameters=parameters)
