def gpio_levels_for_direction(direction):
    return direction == "LEFT", direction == "RIGHT"


def gpio_levels_for_tracking(direction, person_detected):
    left, right = gpio_levels_for_direction(direction)
    return left, right, bool(person_detected)
