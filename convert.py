from PIL import Image
import struct
import sys

def convert_image(input_file, output_file, width=480, height=320):
    try:
        img = Image.open(input_file)
        # Resize to exactly fit your screen
        img = img.resize((width, height))
        img = img.convert('RGB')
        pixels = img.load()

        with open(output_file, 'wb') as f:
            for y in range(height):
                for x in range(width):
                    r, g, b = pixels[x, y]
                    # Convert 24-bit RGB to 16-bit RGB565
                    r5 = (r >> 3) & 0x1F
                    g6 = (g >> 2) & 0x3F
                    b5 = (b >> 3) & 0x1F
                    rgb565 = (r5 << 11) | (g6 << 5) | b5
                    
                    # Pack as Big-Endian (which standard SPI TFTs expect)
                    f.write(struct.pack('>H', rgb565))
        print(f"✅ Successfully converted {input_file} to {output_file}")
    except Exception as e:
        print(f"❌ Error: {e}")

if __name__ == "__main__":
    # Example usage: python convert.py unicorn.jpg unicorn.bin
    if len(sys.argv) == 3:
        convert_image(sys.argv[1], sys.argv[2])
    else:
        print("Usage: python convert.py <input_image> <output_bin>")