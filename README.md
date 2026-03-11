# Stranger Things: Max Escape 🕵️

A Temple Run-style endless runner game built with Unreal Engine 5, featuring Max from Stranger Things escaping Vecna's Mind Lair.

## 📖 Story

In Stranger Things Season 5, Max has been captured by Vecna in the Upside Down. Help Max escape through the dark forest while carrying a precious furniture item!

## 🎮 Gameplay

- **3-Lane System**: Swipe left/right to change lanes
- **Jump**: Swipe up to jump over obstacles (🌲 Trees, 🪨 Rocks)
- **Slide**: Swipe down to slide under obstacles (🌿 Vines)
- **Collect**: 💎 Crystals for bonus points
- **Escape**: Reach the cave to win!

## 🎯 Features

- [x] 3-Lane endless runner mechanics
- [x] Furniture selection (Chair, Lamp, Table, Radio)
- [x] Obstacle system (Trees, Rocks, Vines)
- [x] Gem collection
- [x] Demogorgon & Vecna chasing
- [x] Victory cave sequence
- [x] Running Up That Hill music integration

## 🛠️ Setup

### Prerequisites
- Unreal Engine 5.4+
- Visual Studio 2022 (Windows) / Xcode (Mac)

### Build Instructions

```bash
# Clone the repository
git clone https://github.com/Bosconovitchi/stranger-things-run-ue5.git
cd stranger-things-run-ue5

# Open in UE5
# Double-click StrangerThingsRun.uproject
```

### Packaging

**Android:**
```bash
File → Package Project → Android → ETC2
```

**iOS:**
```bash
File → Package Project → iOS
```

## 📁 Project Structure

```
StrangerThingsRun/
├── Source/
│   └── StrangerThingsRun/
│       ├── StrangerThingsRun.Build.cs
│       ├── StrangerThingsRunCharacter.cpp/.h
│       └── StrangerThingsRunGameMode.cpp/.h
├── Docs/
│   └── Blueprint_Guide.md
└── StrangerThingsRun.uproject
```

## 🎵 Audio

- Main Menu & Victory: "Running Up That Hill" - Kate Bush
- Gameplay: Original soundtrack

## 📱 Target Platforms

- ✅ Android (API 24+)
- ✅ iOS (13.0+)

## 📄 License

MIT License

---

*Max Mayfield © Netflix/Stranger Things*
