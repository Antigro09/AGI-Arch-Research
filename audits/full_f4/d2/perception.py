"""Supervised public RGB/history sensor decoder with four trainable softmax heads."""
from functools import lru_cache
import json
import math
from pathlib import Path

HERE = Path(__file__).resolve().parent
CHECKPOINT = HERE / "encoder_v1.json"
FRAME_SIZE = 24


@lru_cache(maxsize=4096)
def rgb_grid(raster):
    if len(raster) != FRAME_SIZE * FRAME_SIZE * 3:
        raise ValueError("invalid RGB byte count")
    # Sample a fixed uniform 6x6 grid across the whole egocentric camera.
    out = []
    for y in range(2, FRAME_SIZE, 4):
        for x in range(2, FRAME_SIZE, 4):
            i = 3 * (y * FRAME_SIZE + x)
            out.extend((raster[i + k] / 127.5 - 1. for k in range(3)))
    return tuple(out)


def onehot(token):
    return [float(token == v) for v in (0, 1, None)]


def features(public):
    current, past = rgb_grid(public["rgb"]), rgb_grid(public["prev_rgb"])
    messages, previous = public["messages"], public["prev_messages"]
    # Both time points are visible to the sensor heads. The optical head receives
    # no messages, preventing it from simply echoing the caption. Each message
    # head learns the token emission from its own current/previous received field.
    camera = [1., *current, *[.15 * sum(past[j:j+3]) / 3 for j in range(0, len(past), 3)]]
    return [camera] + [[1., *onehot(messages[j]), *[.15 * v for v in onehot(previous[j])]]
                        for j in (1, 2, 3)]


def logits(weights, x):
    return [sum(a * b for a, b in zip(w, x)) for w in weights]


def softmax(values, temperature=1.):
    top = max(values)
    e = [math.exp((z - top) / temperature) for z in values]
    total = sum(e)
    return [z / total for z in e]


class Encoder:
    def __init__(self, weights, temperature, threshold):
        self.weights = weights
        self.temperature = temperature
        self.threshold = threshold

    @classmethod
    def load(cls, path=CHECKPOINT):
        with open(path, encoding="utf-8") as f:
            model = json.load(f)
        if model["format"] != "f4-sensor-linear-v1" or model["raster"] != [24, 24, 3]:
            raise ValueError("unrecognized encoder format")
        return cls(model["weights"], model["temperature"], model["threshold"])

    def predict(self, public):
        vals, conf = [], []
        for i, (w, x) in enumerate(zip(self.weights, features(public))):
            p = softmax(logits(w, x), self.temperature[i])
            j = max(range(3), key=p.__getitem__)
            vals.append(j if j < 2 and p[j] >= self.threshold[i] else None)
            conf.append(p[j])
        return vals, conf
