# Tuto — compiler et lancer du C++ sur ce Mac

> Machine : macOS 15.5 (arm64), Apple clang 17, CMake, **Qt 6.12.1** (Homebrew).
> Toutes les commandes se lancent dans le Terminal, depuis le dossier du projet.

---

## 0. Vérifier l'environnement

```bash
clang++ --version      # compilateur C++ (Apple clang)
cmake --version        # système de build
qmake -v               # Qt : doit afficher « Using Qt version 6.12.1 »
```

Sur macOS, `g++` est un alias de `clang++` : les deux fonctionnent à l'identique.

---

## 1. Programme C++ SANS interface graphique (console)

### a) Un seul fichier

```bash
clang++ -std=c++20 -Wall -Wextra -g mon_fichier.cpp -o mon_prog
./mon_prog
```

| Option | Rôle |
|---|---|
| `-std=c++20` | norme C++20 (`<numbers>`, concepts…). Utiliser `c++17` si le cours est en C++17. |
| `-Wall -Wextra` | active les avertissements utiles |
| `-g` | symboles de debug (pour lldb / VS Code) |
| `-O2` | optimisation (à la place de `-g` pour une version finale) |
| `-o mon_prog` | nom du binaire produit |

Pour un fichier C (`.c`) : `clang -std=c17 -Wall -Wextra -g mon_fichier.c -o mon_prog`.

### b) Plusieurs fichiers `.cpp`

```bash
clang++ -std=c++20 -Wall -Wextra -g main.cpp autre.cpp util.cpp -o mon_prog
./mon_prog
```

⚠️ Il ne doit y avoir **qu'un seul `main()`** parmi les fichiers compilés. Par exemple, ne pas compiler `main.cpp` et `main_raytracing.cpp` ensemble.

Raccourci avec wildcard (attention aux doublons de `main`) :

```bash
clang++ -std=c++20 *.cpp -o mon_prog
```

### c) Avec CMake (recommandé dès 2–3 fichiers)

`CMakeLists.txt` minimal :

```cmake
cmake_minimum_required(VERSION 3.16)
project(MonProjet LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_executable(mon_prog main.cpp autre.cpp util.cpp)
target_compile_options(mon_prog PRIVATE -Wall -Wextra -g)
```

Compilation et exécution :

```bash
cmake -S . -B build
cmake --build build
./build/mon_prog
```

### d) Avec un Makefile (optionnel)

```makefile
CXX      = clang++
CXXFLAGS = -std=c++20 -Wall -Wextra -g
TARGET   = mon_prog
SRCS     = main.cpp autre.cpp util.cpp

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)
```

```bash
make
./mon_prog
```

### e) Depuis VS Code

- Ouvrir le `.cpp`, cliquer sur ▶ **Run C/C++ File** (extension `ms-vscode.cpptools` déjà installée).
- `Ctrl+Shift+B` : build via `.vscode/tasks.json` (déjà présent, compile le fichier actif avec clang).
- `F5` : débogage (lldb).

Le binaire est créé dans le dossier du fichier source, sans extension.

---

## 2. Programme C++ AVEC interface graphique (Qt 6)

Qt est installé dans `/opt/homebrew/opt/qt` (binaires aussi liés dans `/opt/homebrew/bin`).

Il faut **toujours** indiquer à CMake où trouver Qt :

```bash
-DCMAKE_PREFIX_PATH=/opt/homebrew/opt/qt
```

### a) Projet Qt Widgets avec CMake

Arborescence :

```
mon_projet_qt/
├── CMakeLists.txt
└── main.cpp
```

`CMakeLists.txt` :

```cmake
cmake_minimum_required(VERSION 3.16)
project(MonAppQt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)   # indispensable : génère le code des classes QObject
set(CMAKE_AUTOUIC ON)   # génère le code des fichiers .ui (Designer)
set(CMAKE_AUTORCC ON)   # gère les ressources .qrc

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(mon_app main.cpp)
target_link_libraries(mon_app PRIVATE Qt6::Widgets)
```

`main.cpp` :

```cpp
#include <QApplication>
#include <QLabel>
#include <QVBoxLayout>
#include <QWidget>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QWidget fenetre;
    fenetre.setWindowTitle("Ma première fenêtre Qt");
    auto *layout = new QVBoxLayout(&fenetre);
    auto *label  = new QLabel("Bonjour depuis Qt 6 !", &fenetre);
    label->setAlignment(Qt::AlignCenter);
    layout->addWidget(label);
    fenetre.resize(400, 200);
    fenetre.show();

    return app.exec();   // boucle d'événements : bloque jusqu'à la fermeture
}
```

Compiler et lancer :

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH=/opt/homebrew/opt/qt
cmake --build build
./build/mon_app
```

La fenêtre s'ouvre. Fermeture : bouton rouge de la fenêtre, ou `Ctrl+C` dans le terminal.

### b) Version qmake (alternative à CMake)

```bash
qmake -project     # crée un fichier .pro
qmake              # génère le Makefile
make
./mon_app
```

Si l'interface utilise des widgets, ajouter `QT += widgets` dans le `.pro`.

### c) Fichiers `.ui` (éditeur visuel Designer)

```bash
designer fichier.ui     # éditeur glisser-déposer
```

Avec `CMAKE_AUTOUIC ON`, il suffit d'ajouter le `.ui` dans `add_executable(...)` :

```cmake
add_executable(mon_app
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)
```

Le fichier `ui_mainwindow.h` est généré automatiquement.

### d) Qt Quick / QML (interfaces modernes)

Tester un fichier QML directement :

```bash
qml ma_fenetre.qml
```

Pour un projet complet : `find_package(Qt6 REQUIRED COMPONENTS Quick)` puis lier `Qt6::Quick`.

### e) Bundle `.app` et distribution

Un binaire Qt lancé depuis le Terminal affiche bien sa fenêtre. Pour produire un vrai bundle macOS :

```cmake
set_target_properties(mon_app PROPERTIES MACOSX_BUNDLE TRUE)
```

```bash
open build/mon_app.app
```

Pour embarquer les librairies Qt dans le bundle (pour le partager) :

```bash
macdeployqt build/mon_app.app
```

### f) Qt Creator (IDE optionnel)

Non installé. Pour l'ajouter :

```bash
brew install --cask qt-creator
```

---

## 3. Exemples concrets de ce dépôt

### TD6 — un seul fichier

```bash
cd TD6
clang++ -std=c++20 -Wall -Wextra -g move_constructor.cpp -o move_constructor
./move_constructor
```

### TD4 — raytracer (plusieurs fichiers, C++20 obligatoire)

```bash
cd TD4
clang++ -std=c++20 -Wall -Wextra -O2 \
    main_raytracing.cpp Geometry.cpp Image.cpp \
    -o raytracer
./raytracer          # génère Img.ppm dans TD4/
```

`<numbers>` exige **C++20** : avec `-std=c++17`, la compilation échoue.

Convertir le PPM en PNG puis l'ouvrir :

```bash
sips -s format png Img.ppm --out Img.png
open Img.png
```

### TD4 — test des vecteurs (header-only)

```bash
cd TD4
clang++ -std=c++20 -Wall -Wextra -g main_test_vec3.cpp -o test_vec3
./test_vec3
```

### TD5 — exemples

```bash
cd TD5
clang++ -std=c++20 -Wall -Wextra -g swap.cpp -o swap
./swap
```

Idem pour `iterator_generic.cpp`. En revanche, `span.cpp` et `sorting_algorithm.cpp` ne compilent pas tels quels : `Span.h` contient une erreur (« declaration of 'SIZE' shadows template parameter »). Il faut renommer le paramètre de template ou le membre dans `Span.h` avant de compiler.

---

## 4. Erreurs fréquentes et solutions

| Message | Cause / solution |
|---|---|
| `'Qt6' package not found` / `Could not find Qt6` | Ajouter `-DCMAKE_PREFIX_PATH=/opt/homebrew/opt/qt` |
| `undefined reference to vtable for ...` / erreurs `moc` | Activer `set(CMAKE_AUTOMOC ON)` |
| `no member named 'numbers' in namespace 'std'` | Compiler avec `-std=c++20` |
| `multiple definition of 'main'` | Compiler un seul fichier contenant `main()` |
| `Undefined symbols for architecture arm64` | Il manque un `.cpp` (fonction définie ailleurs) dans la commande |
| `xcrun: error: invalid active developer path` | `xcode-select --install` |
| `command not found: qmake` | `eval "$(/opt/homebrew/bin/brew shellenv)"` ou utiliser `/opt/homebrew/opt/qt/bin/qmake` |
| Preview n'ouvre pas `Img.ppm` | `sips -s format png Img.ppm --out Img.png` |
| La fenêtre Qt ne s'affiche pas | Vérifier que `show()` est appelé et que `app.exec()` est bien exécuté ; lancer depuis le Terminal pour voir les erreurs |

---

## 5. Aide-mémoire

| Besoin | Commande |
|---|---|
| Compiler 1 fichier | `clang++ -std=c++20 -Wall -Wextra -g f.cpp -o prog` |
| Lancer | `./prog` |
| Compiler plusieurs fichiers | `clang++ -std=c++20 a.cpp b.cpp -o prog` |
| Projet CMake | `cmake -S . -B build && cmake --build build` |
| Projet CMake + Qt | `cmake -S . -B build -DCMAKE_PREFIX_PATH=/opt/homebrew/opt/qt` |
| Lancer une app Qt | `./build/mon_app` |
| Éditeur visuel Qt | `designer` |
| Version de Qt | `qmake -v` |
| Convertir PPM → PNG | `sips -s format png Img.ppm --out Img.png` |

Bon courage ! 🚀
