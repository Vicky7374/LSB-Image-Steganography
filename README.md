# Image Steganography Using C

## Project Overview

Image Steganography is a technique used to hide secret information inside a digital image without noticeably changing its appearance.

This project implements **Image Steganography using the Least Significant Bit (LSB) technique** in C programming. It allows users to encode secret messages or text file contents into a BMP image and decode the hidden information whenever required.

The LSB technique works by modifying the least significant bits of image pixel data to store secret information while maintaining the visual appearance of the original image.

## Objectives

- To understand the concept of image steganography.
- To implement LSB-based encoding and decoding in C.
- To hide confidential information inside BMP image files.
- To retrieve hidden messages from encoded images.
- To improve practical knowledge of file handling, pointers, bitwise operations, and structures in C.

## Technologies Used

- **Programming Language:** C
- **Steganography Technique:** Least Significant Bit (LSB)
- **File Handling:** Standard C File I/O
- **Image Format:** BMP (Bitmap)
- **Development Environment:** GCC Compiler / VS Code

## Project Features

### 1. Encoding

- Reads the source BMP image.
- Reads secret message data from a text file.
- Embeds secret information into the image using the LSB technique.
- Stores the encoded information in a new output image.
- Preserves the original image data wherever possible.

### 2. Decoding

- Reads the encoded BMP image.
- Extracts hidden information from the least significant bits.
- Identifies and retrieves the embedded secret data.
- Reconstructs the original hidden message or file content.

## Working Principle

The project uses the Least Significant Bit technique to hide data inside image pixels.

Each byte of image data contains 8 bits. The least significant bit is the rightmost bit.

By modifying selected LSBs of image bytes, secret data can be embedded into the image.

For example:

**Original pixel byte:**
`10110110`

**Modified pixel byte:**
`10110111`

Only the last bit is changed, resulting in a very small numerical difference.

The encoding and decoding processes use bitwise operations to embed and extract the hidden information.

## Project Workflow

### Encoding Process

1. Open the source image.
2. Validate the image format.
3. Read the secret file.
4. Check whether the image has sufficient capacity.
5. Copy the required image header information.
6. Embed the secret data into image bytes using LSB operations.
7. Store the encoded data in the output BMP image.

### Decoding Process

1. Open the encoded image.
2. Validate the image format.
3. Extract the embedded information using LSB operations.
4. Identify the hidden data boundaries.
5. Reconstruct the original secret information.
6. Save or display the decoded information.

## How to Compile and Run

### Step 1: Clone the Repository

```bash
git clone YOUR_REPOSITORY_URL
```

### Step 2: Navigate to the Project Directory

```bash
cd Image-Steganography-in-C
```

### Step 3: Compile the Project

```bash
gcc *.c -o steganography
```

### Step 4: Execute the Program

```bash
./steganography
```

On Windows:

```bash
steganography.exe
```

Follow the program instructions to perform encoding or decoding.

## Challenges Faced

- Understanding how image pixel data is stored in BMP format.
- Implementing bitwise operations to modify and extract LSBs.
- Managing binary file operations using C file handling functions.
- Maintaining the correct sequence of hidden data during encoding and decoding.
- Handling image capacity and validating input files.
- Debugging encoding and decoding operations to ensure data integrity.

## Learning Outcomes

Through this project, I gained practical experience in:

- C programming and modular programming.
- Bitwise operators and bit manipulation.
- File handling using `fopen()`, `fread()`, `fwrite()`, and `fclose()`.
- Working with binary files.
- Understanding BMP image structure.
- Implementing encoding and decoding algorithms.
- Memory management and input validation.
- Debugging and problem-solving.

## Future Enhancements

- Support for additional image formats such as PNG.
- Password-based protection for hidden information.
- Encryption of secret data before embedding.
- Improved error handling and validation.
- Support for hiding different types of files.

## Author

**Vicky Kumar**

C Programming | Embedded Systems | Firmware Development

## Acknowledgement

This project was developed as part of my C programming and Embedded Systems learning journey at **Emertxe Information Technology**.

---

*This project is intended for educational purposes and demonstrates basic data-hiding techniques using image steganography.*
