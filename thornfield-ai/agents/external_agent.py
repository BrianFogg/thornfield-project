from interface.tcp_server import TCPServer

class ExternalAgent:
    def __init__(self, host="127.0.0.1", port=8765):
        self.server = TCPServer(host, port)
        self.server.start()


    
    def choose_action(self, observation):
        self.server.send({"type": "observation","observation": observation})
        response = self.server.receive()

        if response.get("type") != "action":
            raise ValueError("Expected an action response")

        return response["action"]

    def update(self, action, reward):
        return

    def record_experience(self, observation, action, reward, next_observation, done, action_succeeded):
        transition = {
            "type": "transition",
            "action": action,
            "reward": reward,
            "observation": next_observation,
            "done": done,
            "action_succeeded": action_succeeded
        }

        self.server.send(transition)
        return transition
    
    def close(self):
        self.server.stop()