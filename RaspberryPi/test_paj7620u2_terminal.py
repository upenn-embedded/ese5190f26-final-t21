import unittest
from unittest.mock import patch

from paj7620u2_terminal import INIT_PAIRS, PAJ7620U2, direction_for_flags


class FakeBus:
    def __init__(self, registers=None):
        self.registers = registers or {}
        self.writes = []

    def write_byte_data(self, address, register, value):
        self.writes.append((address, register, value))

    def read_byte_data(self, address, register):
        return self.registers.get(register, 0)


class GestureMappingTests(unittest.TestCase):
    def test_only_single_left_and_right_gestures_are_reported(self):
        self.assertEqual(direction_for_flags(0x02), "左转")
        self.assertEqual(direction_for_flags(0x01), "右转")
        self.assertIsNone(direction_for_flags(0x00))
        self.assertIsNone(direction_for_flags(0x03))

    def test_reads_direction_from_sensor_gesture_flags(self):
        bus = FakeBus({0x44: 0, 0x43: 0x02})
        sensor = PAJ7620U2(bus)
        self.assertEqual(sensor.read_direction(), "左转")

    def test_wave_is_not_reported_as_a_turn(self):
        bus = FakeBus({0x44: 1, 0x43: 0x01})
        sensor = PAJ7620U2(bus)
        self.assertIsNone(sensor.read_direction())

    def test_initialization_checks_id_and_writes_complete_setup(self):
        bus = FakeBus({0x00: 0x20, 0x01: 0x76})
        sensor = PAJ7620U2(bus)
        with patch("paj7620u2_terminal.time.sleep"):
            sensor.initialize()

        self.assertEqual(len(INIT_PAIRS), 219)
        self.assertEqual(len(bus.writes), len(INIT_PAIRS) + 1)
        self.assertEqual(bus.writes[0], (0x73, 0xEF, 0x00))
        self.assertEqual(bus.writes[1:], [(0x73, reg, value) for reg, value in INIT_PAIRS])
        self.assertEqual(bus.writes[-1], (0x73, 0x7E, 0x01))

    def test_initialization_rejects_wrong_sensor_id(self):
        sensor = PAJ7620U2(FakeBus({0x00: 0, 0x01: 0}))
        with self.assertRaisesRegex(RuntimeError, "Unexpected PAJ7620U2 ID"):
            sensor.initialize()


if __name__ == "__main__":
    unittest.main()
