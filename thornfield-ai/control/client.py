import json
import socket


class ControlClient:
    def __init__(self, host="127.0.0.1", port=7879):
        self.host = host
        self.port = port
        self.socket = None
        self.socket_file = None
        self.request_id = 0

    def connect(self):
        if self.socket is not None:
            return

        self.socket = socket.create_connection(
            (self.host, self.port)
        )

        self.socket_file = self.socket.makefile(
            "r",
            encoding="utf-8"
        )

    def close(self):
        if self.socket_file is not None:
            self.socket_file.close()
            self.socket_file = None

        if self.socket is not None:
            self.socket.close()
            self.socket = None

    def send_request(self, request):
        if self.socket is None:
            raise RuntimeError("Control client is not connected")

        self.request_id += 1

        request["version"] = 1
        request["id"] = self.request_id

        message = json.dumps(request) + "\n"

        self.socket.sendall(
            message.encode("utf-8")
        )

        response_line = self.socket_file.readline()

        if not response_line:
            raise ConnectionError(
                "Thornfield control server closed the connection"
            )

        response = json.loads(response_line)

        if response.get("id") != self.request_id:
            raise RuntimeError(
                "Control response ID does not match request ID"
            )

        return response

    def observe(self):
        request = {
            "type": "observe"
        }

        return self.send_request(request)

    def step(self, action_type, dx=0, dy=0, crop_type=None):
        request = {
            "type": "step",
            "action": {
                "type": action_type,
                "dx": dx,
                "dy": dy,
                "crop_type": crop_type
            }
        }

        return self.send_request(request)

    def move(self, direction):
        movement = {
            "Up": (0, -1),
            "Down": (0, 1),
            "Left": (-1, 0),
            "Right": (1, 0)
        }

        if direction not in movement:
            raise ValueError(
                f"Unknown movement direction: {direction}"
            )

        dx, dy = movement[direction]

        return self.step(
            action_type="Move",
            dx=dx,
            dy=dy
        )

    def __enter__(self):
        self.connect()
        return self

    def __exit__(self, exception_type, exception_value, traceback):
        self.close()