import random

class BanditAgent:
    def __init__(self):

        self.epsilon = 0.1
        self.actions = ["Up", "Down", "Left", "Right"]

        self.action_counts = {
            "Up": 0,
            "Down": 0,
            "Left": 0,
            "Right": 0,
        }

        self.action_values = {
            "Up": 0.0,
            "Down": 0.0,
            "Left": 0.0,
            "Right": 0.0,
        }
    
    def choose_action(self, observation=None):
        random_number =  random.random()

        if random_number < self.epsilon:
            choice = random.choice(self.actions)
        else:
            choice = max(self.action_values, key=self.action_values.get)
        
        return choice

    def update(self, action, reward):
        self.action_counts[action]+=1
        self.action_values[action] = self.action_values[action] +(reward - self.action_values[action]) / self.action_counts[action]