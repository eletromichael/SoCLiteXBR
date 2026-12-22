#Conversão da imagem de entrada.png (512x512 pixels) para uma imagem .h para uma imagem de 64x64 pixels

from PIL import Image

def imagem(image_path, output_header):

    img = Image.open(image_path).convert('L')

    img = img.resize((64, 64))
    width, height = img.size
   
    pixels = list(img.get_flattened_data())

    with open(output_header, "w") as f:
        f.write("// Arquivo gerado automaticamente\n")
        f.write(f"#define IMG_WIDTH {width}\n")
        f.write(f"#define IMG_HEIGHT {height}\n\n")
        f.write("const unsigned char input_image[] = {\n")

        for i, p in enumerate(pixels):
            f.write(f"0x{p:02X}, ")

            if (i + 1) % 16 == 0:
                f.write("\n")

        f.write("\n};\n")

    print(
        f"Sucesso! Header {output_header} "
        f"gerado com dimensões {width}x{height}"
    )


if __name__ == "__main__":
    imagem("entrada.png", "imagem.h")
