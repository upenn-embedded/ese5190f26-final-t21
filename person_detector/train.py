
from pathlib import Path

import torch
from torch.utils.data import DataLoader

from dataset import PersonDataset
from model import TinyPersonNet


EPOCHS = 100
BATCH_SIZE = 8
LEARNING_RATE = 0.001
NUM_WORKERS = 4

SAVE_DIR = Path("checkpoints")
SAVE_DIR.mkdir(exist_ok=True)


def heatmap_loss(logits, target):
    pred = torch.sigmoid(logits)
    pred = pred.clamp(1e-6, 1 - 1e-6)

    positive = (target >= 0.999)
    negative = (target < 0.999)

    pos_loss = (
        -torch.log(pred)
        * (1 - pred).pow(2)
        * positive.float()
    )

    neg_loss = (
        -torch.log(1 - pred)
        * pred.pow(2)
        * (1 - target).pow(4)
        * negative.float()
    )

    num_positive = positive.float().sum()

    if num_positive.item() > 0:
        return (pos_loss.sum() + neg_loss.sum()) / num_positive

    return neg_loss.sum() / logits.shape[0]


def evaluate(model, loader, device):
    model.eval()
    total_loss = 0.0

    with torch.no_grad():
        for images, targets in loader:
            images = images.to(device)
            targets = targets.to(device)

            outputs = model(images)
            loss = heatmap_loss(outputs, targets)

            total_loss += loss.item()

    return total_loss / len(loader)


def main():
    device = torch.device(
        "cuda" if torch.cuda.is_available() else "cpu"
    )
    print("Using:", device)

    train_dataset = PersonDataset("train")
    val_dataset = PersonDataset("valid")

    train_loader = DataLoader(
        train_dataset,
        batch_size=BATCH_SIZE,
        shuffle=True,
        num_workers=NUM_WORKERS,
        pin_memory=(device.type == "cuda")
    )

    val_loader = DataLoader(
        val_dataset,
        batch_size=BATCH_SIZE,
        shuffle=False,
        num_workers=NUM_WORKERS,
        pin_memory=(device.type == "cuda")
    )

    model = TinyPersonNet().to(device)

    optimizer = torch.optim.Adam(
        model.parameters(),
        lr=LEARNING_RATE
    )

    best_val_loss = float("inf")

    for epoch in range(EPOCHS):
        model.train()
        total_train_loss = 0.0

        for images, targets in train_loader:
            images = images.to(device)
            targets = targets.to(device)

            optimizer.zero_grad()

            outputs = model(images)

            loss = heatmap_loss(outputs, targets)

            loss.backward()

            optimizer.step()

            total_train_loss += loss.item()

        train_loss = total_train_loss / len(train_loader)

        val_loss = evaluate(model, val_loader, device)

        print(
            f"Epoch {epoch + 1}/{EPOCHS} | "
            f"Train Loss: {train_loss:.4f} | "
            f"Val Loss: {val_loss:.4f}"
        )

        if val_loss < best_val_loss:
            best_val_loss = val_loss

            torch.save(
                model.state_dict(),
                SAVE_DIR / "best.pt"
            )

    print("Training finished!")
    print("Best model: checkpoints/best.pt")


if __name__ == "__main__":
    main()
