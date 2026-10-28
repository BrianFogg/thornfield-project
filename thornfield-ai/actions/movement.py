import thornfield_cpp

movement_actions = {
    "Up": (0,-1),
    "Down": (0,1),
    "Left": (-1,0),
    "Right": (1,0)
}

def move_peasant(movement_action):
    dx,dy = movement_actions[movement_action]
    action = thornfield_cpp.AgentAction()

    action.type = thornfield_cpp.AgentActionType.Move
    action.dx = dx
    action.dy = dy

    return action