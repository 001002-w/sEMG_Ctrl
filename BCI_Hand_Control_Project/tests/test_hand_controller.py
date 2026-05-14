"""Tests for the hand controller command and safety skeleton."""

from __future__ import annotations

import unittest

from hand_controller import HandCommand, MockHandController, SafetyError


class FakeClock:
    """Controllable monotonic clock for cooldown tests."""

    def __init__(self) -> None:
        self._now = 0.0

    def __call__(self) -> float:
        return self._now

    def advance(self, seconds: float) -> None:
        self._now += seconds


class HandControllerTests(unittest.TestCase):
    """Behavior tests for mock controller and safety layer."""

    def test_mock_controller_records_authorized_command(self) -> None:
        controller = MockHandController()
        controller.connect()

        request = controller.send_command(HandCommand.OPEN_HAND)

        self.assertEqual(request.command, HandCommand.OPEN_HAND)
        self.assertEqual(len(controller.command_history()), 1)

    def test_mock_controller_requires_connection(self) -> None:
        controller = MockHandController()

        with self.assertRaises(ConnectionError):
            controller.send_command(HandCommand.OPEN_HAND)

    def test_safety_layer_rejects_commands_during_cooldown(self) -> None:
        clock = FakeClock()
        controller = MockHandController(clock=clock)
        controller.connect()

        controller.send_command(HandCommand.OPEN_HAND)

        with self.assertRaises(SafetyError):
            controller.send_command(HandCommand.CLOSE_HAND)

    def test_safety_layer_allows_commands_after_cooldown(self) -> None:
        clock = FakeClock()
        controller = MockHandController(clock=clock)
        controller.connect()

        controller.send_command(HandCommand.OPEN_HAND)
        clock.advance(0.5)
        controller.send_command(HandCommand.CLOSE_HAND)

        self.assertEqual(len(controller.command_history()), 2)

    def test_emergency_stop_blocks_normal_commands_until_reset(self) -> None:
        controller = MockHandController()
        controller.connect()

        controller.emergency_stop()

        with self.assertRaises(SafetyError):
            controller.send_command(HandCommand.OPEN_HAND)

        controller.reset()
        controller.send_command(HandCommand.OPEN_HAND)

        self.assertFalse(controller.emergency_stopped)

    def test_move_finger_requires_safe_position(self) -> None:
        controller = MockHandController()
        controller.connect()

        with self.assertRaises(SafetyError):
            controller.send_command(HandCommand.MOVE_FINGER, finger=1, position=2.0)


if __name__ == "__main__":
    unittest.main()
