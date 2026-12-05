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

All graphics functions follow the same invocation format. They all require a pointer to a `pixel_list_t` to be setup. A `pixel_list_t` can be created in the following way:

```
pixel_t *pixels = malloc(sizeof(pixel_t));
if (pixels == NULL) {
  return;
}
pixel_list_t list = {.pixels = pixels, .count = 0, .capacity = 1};
```

`count` and `capacity` should be initialized to the appropriate values depending on how `pixels` is initiallized.

Once a `pixel_list_t` has been created, its address can be passed to any of the following graphics functions to write to it:

- `draw_bitmap(pixel_list_t* list, bitmap_t* bitmap, point_t loc, color_t color, uint8_t scale)`
- `draw_circle(pixel_list_t* list, point_t center, int radius, color_t color, int thickness, int fill)`
- `draw_text(pixel_list_t* list, char* text, point_t loc, color_t color, uint8_t scale)`
- `draw_line(pixel_list_t* list, point_t start, point_t end, color_t color, int antialiasing, int thickness)`
- `draw_polygon_center(pixel_list_t* list, point_t center, int num_sides, int circumradius, color_t color, int thickness, int fill, int antialiasing)`
- `draw_polygon_vertices(pixel_list_t* list, point_t* vertices, int num_sides, color_t color, int thickness, int fill, int antialiasing)`
- `fill_quad(pixel_list_t* pixels, point_t corners[4], color_t color, int antialiasing)`
