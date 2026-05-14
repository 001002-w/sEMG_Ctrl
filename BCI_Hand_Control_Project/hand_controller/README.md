# hand_controller

This package defines the robotic hand command boundary for the upper-computer
software.

## Current Scope

- Standard hand commands live in `commands.py`.
- Safety checks live in `safety.py`.
- `MockHandController` records accepted commands without touching hardware.
- Real serial or embedded adapters should reuse the same command and safety
  layer before sending bytes to a device.

## Command Flow

```text
decoder/control_mapping
        |
        v
HandCommandRequest
        |
        v
CommandSafetyLayer
        |
        v
MockHandController now, serial controller later
```

## Example

```python
from hand_controller import HandCommand, MockHandController

controller = MockHandController()
controller.connect()
controller.send_command(HandCommand.OPEN_HAND)
controller.emergency_stop()
controller.reset()
```
