import thornfield_cpp

from actions.movement import move_peasant


def execute_headless_action(env, choice):
    #Wait
    if choice == "Wait":
        action = thornfield_cpp.AgentAction()
        action.type = thornfield_cpp.AgentActionType.Wait

        return env.step(action)
    #Till
    if choice == "Till":
        action = thornfield_cpp.AgentAction()
        action.type = thornfield_cpp.AgentActionType.Till

        return env.step(action)
    #Plant
    crop_types = {
            "PlantWheat": thornfield_cpp.CropType.Wheat,
            "PlantCorn": thornfield_cpp.CropType.Corn,
            "PlantCarrot": thornfield_cpp.CropType.Carrot,
            "PlantPotato": thornfield_cpp.CropType.Potato,
        }

    if choice in crop_types:
        action = thornfield_cpp.AgentAction()
        action.type = thornfield_cpp.AgentActionType.Plant

        action.crop_type = crop_types[choice]

        return env.step(action)

    #Harvest
    if choice == "Harvest":
        action = thornfield_cpp.AgentAction()
        action.type = thornfield_cpp.AgentActionType.Harvest

        return env.step(action)

    action = move_peasant(choice)
    return env.step(action)


def execute_visible_action(client, choice):
    if choice == "Wait":
        return client.step("Wait")
    if choice == "Till":
        return client.step("Till")
    if choice in ("PlantWheat", "PlantCorn", "PlantCarrot", "PlantPotato"):
        crop = choice.removeprefix("Plant")
        return client.step("Plant", crop_type=crop)
    if choice == "Harvest":
        return client.step("Harvest")

    return client.move(choice)