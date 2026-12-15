"""Backbones for Phase 1.

`resnet18_cifar` follows Mammoth's `backbone/ResNetBlock.py` (resnet18, nf=64): 3x3 stem with
stride 1, no max-pool, four stages of two BasicBlocks (64, 128, 256, 512), global average
pool, one linear layer to 100 classes. PyTorch default initialisation. 11.2 M parameters.

`CosineLinear` is the head of the original ER-ACE code (Mammoth's `CustomLinear`, scale 10,
no bias). Mammoth added it to `er_ace` in 2024; the X-DER paper's ER-ACE numbers (2022)
used the plain linear head. Which one reproduces the published number is checked, not
assumed (README.md, "Gate G0").
"""
from __future__ import annotations

import torch
import torch.nn as nn
import torch.nn.functional as F


class BasicBlock(nn.Module):
    def __init__(self, cin: int, cout: int, stride: int = 1):
        super().__init__()
        self.conv1 = nn.Conv2d(cin, cout, 3, stride, 1, bias=False)
        self.bn1 = nn.BatchNorm2d(cout)
        self.conv2 = nn.Conv2d(cout, cout, 3, 1, 1, bias=False)
        self.bn2 = nn.BatchNorm2d(cout)
        self.shortcut = nn.Sequential()
        if stride != 1 or cin != cout:
            self.shortcut = nn.Sequential(nn.Conv2d(cin, cout, 1, stride, bias=False), nn.BatchNorm2d(cout))

    def forward(self, x):
        out = F.relu(self.bn1(self.conv1(x)))
        out = self.bn2(self.conv2(out))
        return F.relu(out + self.shortcut(x))


class ResNet18Cifar(nn.Module):
    def __init__(self, num_classes: int = 100, nf: int = 64):
        super().__init__()
        self.conv1 = nn.Conv2d(3, nf, 3, 1, 1, bias=False)
        self.bn1 = nn.BatchNorm2d(nf)
        layers, cin = [], nf
        for i, stride in enumerate((1, 2, 2, 2)):
            cout = nf * 2**i
            layers.append(nn.Sequential(BasicBlock(cin, cout, stride), BasicBlock(cout, cout, 1)))
            cin = cout
        self.layers = nn.Sequential(*layers)
        self.feature_dim = cin
        self.classifier = nn.Linear(cin, num_classes)

    def features(self, x):
        out = F.relu(self.bn1(self.conv1(x)))
        out = self.layers(out)
        return F.adaptive_avg_pool2d(out, 1).flatten(1)

    def forward(self, x):
        return self.classifier(self.features(x))


class CosineLinear(nn.Module):
    def __init__(self, cin: int, cout: int, scale: float = 10.0):
        super().__init__()
        self.L = nn.Linear(cin, cout, bias=False)
        self.scale = scale

    def forward(self, x):
        xn = x / (x.norm(dim=1, keepdim=True) + 1e-5)
        w = self.L.weight
        wn = w / (w.norm(dim=1, keepdim=True) + 1e-5)
        return self.scale * xn @ wn.t()


def resnet18_cifar(num_classes: int = 100, cosine_head: bool = False) -> ResNet18Cifar:
    net = ResNet18Cifar(num_classes)
    if cosine_head:
        net.classifier = CosineLinear(net.feature_dim, num_classes)
    return net


def n_params(net: nn.Module) -> int:
    return sum(p.numel() for p in net.parameters())
