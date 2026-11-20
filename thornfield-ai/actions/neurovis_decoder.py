
def decode_action(outputs):
    moves = ["Up","Down","Left","Right"]
    max_index = outputs.index(max(outputs))
    return moves[max_index]
