import socket
import json

class TCPServer:
    def __init__(self, host="127.0.0.1", port=8765):
        self.host = host
        self.port = port
        self.server_socket = None
        self.connection = None
        self.reader = None

    def start(self):
        self.server_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

        try:
            self.server_socket.bind((self.host, self.port))
            self.server_socket.listen(1)

            print(f"Waiting for external AI on {self.host}:{self.port}")

            self.connection, address = self.server_socket.accept()
            self.reader = self.connection.makefile("r", encoding="utf-8")

            print(f"External AI connected: {address}")

        except Exception:
            self.stop()
            raise

    def send(self, message):
        json_message = json.dumps(message)
        final_message = (json_message + "\n").encode("utf-8")
        self.connection.sendall(final_message)

    def receive(self):
        line = self.reader.readline()

        if line == "":
            raise ConnectionError("External AI disconnected")

        return json.loads(line)

    def stop(self):
        if self.reader is not None:
            self.reader.close()
            self.reader = None
        
        if self.connection is not None:
            self.connection.close()
            self.connection = None
        
        if self.server_socket is not None:
            self.server_socket.close()
            self.server_socket = None
