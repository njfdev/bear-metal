<p align="center">
<img width="700" alt="bear-metal-hero" src="https://github.com/user-attachments/assets/d90afcbc-e59c-46b6-9464-f4451a7cd51e" />
</p>

# Bear Metal OS

Bear Metal OS is an x86 bare-metal operating system designed by Nicholas Fasching and Jackson Vliet. A small kernel provides many essential functions for writing programs, including: 2D vector and bitmap graphics, hardware interrupts, heap allocation, timing, keyboard input, and pseudorandom numbers.

To run Bear Metal OS, the project includes setup with the GRUB bootloader and QEMU to run the OS in a virtual machine.

# Installation

## macOS (Apple Silicon)

Begin by installing Homebrew and following the `Next steps:` instructions when it finishes:

```
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
```

Then install the required packages using `brew`:

```
brew install x86_64-elf-grub qemu xorriso mtools nasm i686-elf-gcc curl
```

## Debian Linux/WSL (x86)

Install the required packages using `apt`:

```
sudo apt update
sudo apt upgrade
sudo apt install -y qemu-system qemu-utils xorriso mtools clang grub-common grub-efi-amd64-bin make nasm gcc gcc-multilib
```

# Running

Once the required packages are installed, navigate to the `bear-metal` directory in a terminal. Run the following command to build and run the OS:

```
make run
```

A QEMU window will appear and automatically boot into the OS.

<img width="1335" height="1061" alt="Screenshot 2026-12-06 at 10 32 58 AM" src="https://github.com/user-attachments/assets/d327925d-7452-470e-a936-606179454384" />

## Controls

Click on the QEMU window so it captures keyboard input. To escape the QEMU window, press `Ctrl + Alt + G` (Windows/Linux) or `Control + Option + G` (macOS).

Otherwise, the controls are pretty simple:
- `Up Arrow` - Jump (and start the game)
- `Down Arrow` - Crouch when standing, fall faster when mid-air
- `Enter` - Restart the game

On the start screen, press the Up Arrow to start the game. While running or after losing by colliding with an obstacle, press Enter to restart the game.
