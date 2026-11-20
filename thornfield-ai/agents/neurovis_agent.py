class NeuroVisAgent:
    def __init__(self,bridge):
        self.bridge = bridge

    
    def choose_action(self, observation):
        list_item = [0.9, 0.4, -0.8]
        output = self.bridge.predict(list_item)
        print(output)
        return

    def update(self, action, reward):
        return