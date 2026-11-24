
import json
import subprocess
from pathlib import Path


class NeuroVisBridge:
    def __init__(self, model_filename="thornmind_version_1.json"):
        repo_root = Path(__file__).resolve().parents[2]
        neurovis_root = repo_root / "neurovis"

        self.executable_path = neurovis_root / "neurovis.exe"
        self.working_directory = neurovis_root
        self.model_filename = model_filename
        self.process = None

    def start(self):
        if self.process is not None and self.process.poll() is None:
            return

        self.process = subprocess.Popen(
            [self.executable_path, "run", self.model_filename],
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            text=True,
            encoding="utf-8",
            cwd=str(self.working_directory),
        )

    def predict(self, inputs):
        if self.process is None or self.process.poll() is not None:
            raise RuntimeError("NeuroVis is not running")

        request = json.dumps({
            "type": "predict",
            "inputs": inputs
        })

        self.process.stdin.write(request + "\n")
        self.process.stdin.flush()

        response = json.loads(self.process.stdout.readline())

        if "error" in response:
            raise RuntimeError(response["error"])

        return response["outputs"]

    def send_experience(self, experience):
        if self.process is None or self.process.poll() is not None:
            raise RuntimeError("NeuroVis is not running")

        request = json.dumps({
            "type": "experience",
            **experience
        })

        self.process.stdin.write(request + "\n")
        self.process.stdin.flush()

        response = json.loads(self.process.stdout.readline())

        if "error" in response:
            raise RuntimeError(response["error"])

        return response["status"]

    def stop(self):
        if self.process is None:
            return

        if self.process.poll() is None:
            self.process.stdin.close()
            try:
                self.process.wait(timeout=5)
            except subprocess.TimeoutExpired:
                self.process.kill()
                self.process.wait()

        if self.process.stdout:
            self.process.stdout.close()

        self.process = None

    def __enter__(self):
        self.start()
        return self

    def __exit__(self, exc_type, exc_value, traceback):
        self.stop()
