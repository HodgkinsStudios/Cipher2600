.PHONY: all core frontend emulator install clean
all: frontend
core:
	cmake -S . -B build/core -DCMAKE_BUILD_TYPE=Release -DCIPHER2600_BUILD_FRONTEND=OFF
	cmake --build build/core --parallel
frontend:
	cmake -S . -B build/frontend -DCMAKE_BUILD_TYPE=Release -DCIPHER2600_BUILD_FRONTEND=ON
	cmake --build build/frontend --parallel
emulator:
	./scripts/build_emulator.sh
install:
	cmake --install build/frontend
clean:
	cmake -E rm -rf build
