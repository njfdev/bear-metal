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

# Using Graphics
All graphics functions follow the same invocation format. They all require a pointer to a `PixelList` to be setup. A `PixelList` can be created in the following way:

```
Pixel *pixels = malloc(sizeof(Pixel));
if (pixels == NULL) {
  return;
}
PixelList list = {.pixels = pixels, .count = 0, .capacity = 1};
```

`count` and `capacity` should be initialized to the appropriate values depending on how `pixels` is initiallized.

Once a `PixelList` has been created, its address can be passed to any of the following graphics functions to write to it:

- `draw_bitmap(PixelList* list, Bitmap* bitmap, Point loc, Color color, uint8_t scale)`: Writes the specified bitmap to the `PixelList`

