
import torch
import torch.nn as nn
import torch.nn.functional as F


class ConvBlock(nn.Module):
    def __init__(self, in_ch, out_ch, stride=1):
        super().__init__()

        self.block = nn.Sequential(
            nn.Conv2d(
                in_ch,
                out_ch,
                kernel_size=3,
                stride=stride,
                padding=1,
                bias=False
            ),
            nn.BatchNorm2d(out_ch),
            nn.ReLU(inplace=True)
        )

    def forward(self, x):
        return self.block(x)


class TinyPersonNet(nn.Module):
    def __init__(self):
        super().__init__()

        # Backbone
        self.conv1 = ConvBlock(3, 16, stride=2)
        self.conv2 = ConvBlock(16, 32, stride=2)
        self.conv3 = ConvBlock(32, 64, stride=2)

        self.fusion = ConvBlock(32 + 64, 32)

        self.head = nn.Conv2d(
            32, 1, kernel_size=1
        )

    def forward(self, x):
        # Input: [B, 3, 256, 256]

        f1 = self.conv1(x)
        # [B, 16, 128, 128]

        f2 = self.conv2(f1)
        # [B, 32, 64, 64]

        f3 = self.conv3(f2)
        # [B, 64, 32, 32]

        up = F.interpolate(
            f3,
            size=f2.shape[-2:],
            mode="bilinear",
            align_corners=False
        )
        # [B, 64, 64, 64]

        fused = torch.cat([f2, up], dim=1)
        # [B, 96, 64, 64]

        fused = self.fusion(fused)
        # [B, 32, 64, 64]

        logits = self.head(fused)
        # [B, 1, 64, 64]

        return logits


if __name__ == "__main__":
    model = TinyPersonNet()

    x = torch.randn(1, 3, 256, 256)
    y = model(x)

    params = sum(p.numel() for p in model.parameters())

    print("Input:", x.shape)
    print("Output:", y.shape)
    print("Parameters:", params)
