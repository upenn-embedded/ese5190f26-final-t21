
from pathlib import Path

import numpy as np
import torch
from PIL import Image
from torch.utils.data import Dataset


# Original Roboflow dataset
DATA_ROOT = Path(
    r"C:\Users\dochi\yolo_scratch\datasets\Person_detection_roboflow"
)

IMAGE_SIZE = 256
HEATMAP_SIZE = 64


class PersonDataset(Dataset):

    def __init__(self, split="train"):
        self.image_dir = DATA_ROOT / split / "images"
        self.label_dir = DATA_ROOT / split / "labels"

        if not self.image_dir.exists():
            raise FileNotFoundError(self.image_dir)

        self.image_paths = sorted(
            p for p in self.image_dir.iterdir()
            if p.suffix.lower() in (".jpg", ".jpeg", ".png")
        )

        if not self.image_paths:
            raise ValueError(f"No images in {self.image_dir}")

    def __len__(self):
        return len(self.image_paths)

    def __getitem__(self, index):
        image_path = self.image_paths[index]

        image = Image.open(image_path).convert("RGB")
        image = image.resize((IMAGE_SIZE, IMAGE_SIZE))

        array = np.asarray(image, dtype=np.float32) / 255.0
        image_tensor = torch.from_numpy(array).permute(2, 0, 1)

        heatmap = torch.zeros(
            (1, HEATMAP_SIZE, HEATMAP_SIZE),
            dtype=torch.float32
        )

        label_path = self.label_dir / (image_path.stem + ".txt")

        if label_path.exists():
            with open(label_path, "r", encoding="utf-8") as file:
                for line in file:
                    values = line.strip().split()

                    if len(values) != 5:
                        continue

                    class_id, xc, yc, w, h = map(float, values)

                    if int(class_id) != 0:
                        continue

                    px = round(xc * (HEATMAP_SIZE - 1))
                    py = round(yc * (HEATMAP_SIZE - 1))

                    px = max(0, min(HEATMAP_SIZE - 1, px))
                    py = max(0, min(HEATMAP_SIZE - 1, py))

                    self.draw_gaussian(heatmap[0], px, py)

        return image_tensor, heatmap

    @staticmethod
    def draw_gaussian(heatmap, cx, cy, sigma=2.0):
        radius = int(3 * sigma)

        x0 = max(0, cx - radius)
        x1 = min(HEATMAP_SIZE, cx + radius + 1)
        y0 = max(0, cy - radius)
        y1 = min(HEATMAP_SIZE, cy + radius + 1)

        yy, xx = torch.meshgrid(
            torch.arange(y0, y1),
            torch.arange(x0, x1),
            indexing="ij"
        )

        gaussian = torch.exp(
            -((xx - cx) ** 2 + (yy - cy) ** 2)
            / (2 * sigma ** 2)
        )

        heatmap[y0:y1, x0:x1] = torch.maximum(
            heatmap[y0:y1, x0:x1],
            gaussian
        )


if __name__ == "__main__":
    dataset = PersonDataset("train")

    print("Number of images:", len(dataset))

    image, heatmap = dataset[0]

    print("Image shape:", image.shape)
    print("Heatmap shape:", heatmap.shape)
    print("Maximum heatmap value:", heatmap.max().item())
