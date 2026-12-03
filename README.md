# Bear Metal OS

A bare-metal OS that is able to run a game similar to the Chrome dino game.

# Installation

## macOS

Begin by installing Homebrew and following the `Next steps:` instructions when it finishes:

```
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
```

Then install the required packages using `brew`:

```
brew install x86_64-elf-grub qemu xorriso mtools nasm i686-elf-gcc curl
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

- `draw_bitmap(PixelList* list, Bitmap* bitmap, Point loc, Color color, uint8_t scale)`
- `draw_circle(PixelList* list, Point center, int radius, Color color, int thickness, int fill)`
- `draw_text(PixelList* list, char* text, Point loc, Color color, uint8_t scale)`
- `draw_line(PixelList* list, Point start, Point end, Color color, int antialiasing, int thickness)`
- `draw_polygon_center(PixelList* list, Point center, int num_sides, int circumradius, Color color, int thickness, int fill, int antialiasing)`
- `draw_polygon_vertices(PixelList* list, Point* vertices, int num_sides, Color color, int thickness, int fill, int antialiasing)`
- `fill_quad(PixelList* pixels, Point corners[4], Color color, int antialiasing)`
