
from pathlib import Path

import numpy as np
import torch
import torch.nn.functional as F
import matplotlib.pyplot as plt
from PIL import Image

from model import TinyPersonNet


IMAGE_PATH = Path(
    r"C:\Users\dochi\yolo_scratch\tests\test1.jpg"
)

WEIGHTS_PATH = Path("checkpoints/best.pt")

IMAGE_SIZE = 256
THRESHOLD = 0.30
MAX_PEAKS = 10


def main():
    device = torch.device(
        "cuda" if torch.cuda.is_available() else "cpu"
    )

    print("Device:", device)
    model = TinyPersonNet().to(device)

    state_dict = torch.load(
        WEIGHTS_PATH,
        map_location=device,
        weights_only=True
    )

    model.load_state_dict(state_dict)
    model.eval()

    original = Image.open(IMAGE_PATH).convert("RGB")
    width, height = original.size

    resized = original.resize((IMAGE_SIZE, IMAGE_SIZE))

    array = np.asarray(resized, dtype=np.float32) / 255.0

    x = torch.from_numpy(array)
    x = x.permute(2, 0, 1).unsqueeze(0)
    x = x.to(device)

    print("Input shape:", x.shape)

    with torch.inference_mode():
        logits = model(x)
        heatmap = torch.sigmoid(logits)

    print("Output shape:", heatmap.shape)

    heatmap_np = heatmap[0, 0].cpu().numpy()

    print("Heatmap min:", heatmap_np.min())
    print("Heatmap max:", heatmap_np.max())

    pooled = F.max_pool2d(
        heatmap,
        kernel_size=5,
        stride=1,
        padding=2
    )

    peaks = (heatmap == pooled) & (heatmap > THRESHOLD)

    ys, xs = torch.where(peaks[0, 0])

    scores = heatmap[0, 0, ys, xs]

    order = torch.argsort(scores, descending=True)

    heat_h, heat_w = heatmap_np.shape
    centers = []

    for index in order[:MAX_PEAKS].tolist():
        grid_x = xs[index].item()
        grid_y = ys[index].item()
        score = scores[index].item()

        cx = grid_x / (heat_w - 1) * (width - 1)
        cy = grid_y / (heat_h - 1) * (height - 1)

        centers.append((cx, cy, score))

        print(
            f"Person center: ({cx:.1f}, {cy:.1f}) "
            f"Score: {score:.3f}"
        )

    heatmap_large = F.interpolate(
        heatmap,
        size=(height, width),
        mode="bilinear",
        align_corners=True
    )[0, 0].cpu().numpy()

    original_np = np.asarray(original)

    fig, axes = plt.subplots(1, 3, figsize=(15, 5))

    axes[0].imshow(original_np)
    axes[0].set_title("Original Image")

    im = axes[1].imshow(
        heatmap_np,
        cmap="inferno",
        vmin=0,
        vmax=1
    )
    axes[1].set_title("Predicted Heatmap")
    fig.colorbar(im, ax=axes[1], fraction=0.046)

    axes[2].imshow(original_np)
    axes[2].imshow(
        heatmap_large,
        cmap="inferno",
        alpha=0.55,
        vmin=0,
        vmax=1
    )

    for cx, cy, score in centers:
        axes[2].scatter(
            cx, cy,
            c="cyan",
            s=60,
            marker="x",
            linewidths=2
        )

        axes[2].text(
            cx + 8,
            cy,
            f"{score:.2f}",
            color="cyan",
            fontsize=10
        )

    axes[2].set_title("Heatmap Overlay + Centers")

    for ax in axes:
        ax.axis("off")

    plt.tight_layout()
    plt.savefig("prediction_heatmap.png", dpi=180)
    plt.show()

    print("Saved: prediction_heatmap.png")


if __name__ == "__main__":
    main()
