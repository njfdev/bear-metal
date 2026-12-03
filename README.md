# Bear Metal OS

A bare-metal OS that is able to run a game similar to the Chrome dino game.

# Installation

## macOS

Begin by installing Homebrew:

```
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
```

Then install the required packages using `brew`:

```
brew install x86_64-elf-grub qemu-system-x86_64 xorriso mtools nasm i686-elg-gcc curl make
```

## Debian Linux/WSL

Install the required packages using `apt`:

```
sudo apt install -y qemu-system qemu-utils xorriso mtools clang grub-common grub-efi-amd64-bin make nasm gcc
```

# Running
Once the required packages are installed, navigate to the `bear-metal` directory. Run the following command to run the game:

```
make run
```


