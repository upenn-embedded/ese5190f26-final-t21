import unittest

from target_selection import select_target


class TargetSelectionTests(unittest.TestCase):
    def test_keeps_current_target_when_it_is_still_visible(self):
        index, target_id = select_target([4, 9], [0.55, 0.95], 4)
        self.assertEqual((index, target_id), (0, 4))

    def test_reacquires_best_visible_person_when_target_disappears(self):
        index, target_id = select_target([7, 12], [0.6, 0.9], 4)
        self.assertEqual((index, target_id), (1, 12))

    def test_preserves_target_during_frames_without_detections(self):
        index, target_id = select_target([], [], 4)
        self.assertIsNone(index)
        self.assertEqual(target_id, 4)

    def test_reacquires_person_after_empty_frames_with_a_new_tracker_id(self):
        index, target_id = select_target([], [], 4)
        self.assertIsNone(index)

        index, target_id = select_target([11], [0.85], target_id)
        self.assertEqual((index, target_id), (0, 11))

    def test_selects_person_before_tracker_assigns_ids(self):
        index, target_id = select_target(None, [0.4, 0.8], None)
        self.assertEqual(index, 1)
        self.assertIsNone(target_id)


if __name__ == "__main__":
    unittest.main()
