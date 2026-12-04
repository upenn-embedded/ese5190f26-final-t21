import unittest

from tracking_io import gpio_levels_for_direction, gpio_levels_for_tracking


class DirectionOutputTests(unittest.TestCase):
    def test_left_turn_activates_only_left_output(self):
        self.assertEqual(gpio_levels_for_direction("LEFT"), (True, False))

    def test_right_turn_activates_only_right_output(self):
        self.assertEqual(gpio_levels_for_direction("RIGHT"), (False, True))

    def test_center_and_no_person_deactivate_both_outputs(self):
        self.assertEqual(gpio_levels_for_direction("CENTER"), (False, False))
        self.assertEqual(gpio_levels_for_direction("NO PERSON"), (False, False))

    def test_follow_output_only_drives_forward_while_person_is_visible(self):
        self.assertEqual(gpio_levels_for_tracking("LEFT", True), (True, False, True))
        self.assertEqual(gpio_levels_for_tracking("CENTER", True), (False, False, True))
        self.assertEqual(
            gpio_levels_for_tracking("NO PERSON", False),
            (False, False, False),
        )


if __name__ == "__main__":
    unittest.main()
