import thornfield_cpp

from actions.movement import move_peasant


def execute_headless_action(env, choice):
    if choice == "Wait":
        action = thornfield_cpp.AgentAction()
        action.type = thornfield_cpp.AgentActionType.Wait

        return env.step(action)

    action = move_peasant(choice)
    return env.step(action)


def execute_visible_action(client, choice):
    if choice == "Wait":
        return client.step("Wait")

    return client.move(choice)