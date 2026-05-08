# Qt5 Setup

Az alkalmazás Qt5 (verzió 5.x) grafikus keretrendszerre épül. A fordításhoz szükséges a Qt5 fejlesztői csomagok.

## Telepítés

### Fedora / RHEL / CentOS
```bash
sudo dnf install qt5-qtbase-devel qt5-qttools-devel
```

### Ubuntu / Debian
```bash
sudo apt-get install qt5-qmake qtbase5-dev qtbase5-dev-tools
```

### macOS (Homebrew)
```bash
brew install qt5
```

### Egyéb disztribúciók
Használd az `apt`, `yum`, `pacman` vagy egyéb csomagkezelőt az adott rendszeredhez.

## Build Qt-vel

Miután telepítette a Qt5 fejlesztői csomagokat:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build
```

## Futtatás

Az alkalmazás grafikus ablakban (GUI) fog megnyílni:
```bash
./build/src/format_converter
```
