# Image Steganography Using C

## Overview

Image Steganography is a command-line application developed in C that hides and retrieves secret information within BMP images using the Least Significant Bit (LSB) technique.

The project demonstrates how secret data can be embedded within image pixel data while minimizing visible changes to the original image.

## Features

- Encoding secret data into BMP images.
- Decoding hidden information from stego images.
- Least Significant Bit (LSB) manipulation.
- Image capacity validation.
- Binary file handling.
- BMP image processing.
- Command-line interface.
- Modular programming.
- Makefile-based compilation.

## Technologies and Concepts Used

- C Programming
- Bitwise Operators
- File Handling
- Pointers
- Structures
- Binary Data Processing
- Command-Line Arguments
- Image Processing
- GCC
- Makefile

## Project Structure

| File | Description |
|---|---|
| main.c | Program entry point and operation selection |
| encode.c | Encoding implementation |
| encode.h | Encoding function declarations |
| decode.c | Decoding implementation |
| decode.h | Decoding function declarations |
| common.h | Common definitions |
| types.h | User-defined data types |
| Makefile | Project compilation |
| beautiful.bmp | Sample input image |
| secret.txt | Sample secret information |
| stego.bmp | Sample encoded image |

## Working Principle

### Encoding

1. Read the source BMP image.
2. Validate the input files and image capacity.
3. Preserve the BMP header.
4. Convert secret information into binary bits.
5. Embed secret bits into the least significant bits of image data.
6. Generate the encoded stego image.

### Decoding

1. Open the encoded BMP image.
2. Extract hidden information from the least significant bits.
3. Reconstruct the original secret data.
4. Save the recovered information.

## Compilation

Compile the project using the provided Makefile:

```bash
make
```

## Applications

- Digital watermarking.
- Concealed data communication.
- Multimedia data hiding.
- Information protection research.
- Digital image processing.

## Learning Outcomes

- Understanding binary file operations.
- Practical implementation of bitwise operators.
- BMP image format processing.
- Encoding and decoding algorithms.
- Modular programming in C.
- Command-line argument handling.

## Limitations

- Designed for BMP images.
- Data capacity depends on the image size.
- Image compression or modification may destroy hidden information.
- Steganography conceals information but does not provide encryption by itself.

## Author

Praveen (Praveen-PK9999)
