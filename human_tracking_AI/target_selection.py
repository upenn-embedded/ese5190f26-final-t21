def select_target(track_ids, confidences, current_target_id):
    if not confidences:
        return None, current_target_id

    if track_ids is not None and current_target_id in track_ids:
        return track_ids.index(current_target_id), current_target_id

    best_index = max(range(len(confidences)), key=confidences.__getitem__)
    next_target_id = (
        track_ids[best_index] if track_ids is not None else current_target_id
    )
    return best_index, next_target_id
