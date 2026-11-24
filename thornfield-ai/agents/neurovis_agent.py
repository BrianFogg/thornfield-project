from observations.neurovis_encoder import encode_observation
from actions.neurovis_decoder import decode_action

class NeuroVisAgent:
    def __init__(self,bridge):
        self.bridge = bridge

    
    def choose_action(self, observation):
        observation_encoded = encode_observation(observation)
        output = self.bridge.predict(observation_encoded)
        return decode_action(output)

    def update(self, action, reward):
        return

    def record_experience(self, observation, action, reward, next_observation, done):
        moves = ["Up","Down","Left","Right"]
        action_index = moves.index(action)
        experience =  {
            "state": encode_observation(observation),
            "action": action_index,
            "reward": reward,
            "next_state": encode_observation(next_observation),
            "done": done
        }
        self.bridge.send_experience(experience)
        return experience