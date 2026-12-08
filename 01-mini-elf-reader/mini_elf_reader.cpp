#include <fstream>
#include <iostream>
#include <vector>
#include <cstdint>
#include <elf.h>


int main(int argc, char* argv[])
{
    if (argc != 2){
        std::cerr << "Usage: " << argv[0] << "<filename>";
        return 1;
    }

    std::ifstream getInput(argv[1], std::ios::binary | std::ios::ate);

    if (!getInput){
        std::cerr << "File cannot be read: ";
        return 1;
    }

    // get the position of read pointer
    auto size = getInput.tellg();
    std::vector<uint8_t> storeRawBytes(size);

    // go back to beginning
    getInput.seekg(0, std::ios::beg);
    // store in array
    getInput.read(reinterpret_cast<char*>(storeRawBytes.data()), size);

    // check if array has enough bytes to be a valid ELF
    if (storeRawBytes.size() < sizeof(Elf64_Ehdr)){
        std::cerr << "File too small to be a valid ELF\n";
        return 1;
    }

    // put the bytes from array to the struct
    // starting at the every beginning gives the program and section header
    const Elf64_Ehdr* ehdr = reinterpret_cast<const Elf64_Ehdr*>(storeRawBytes.data());

    // check if the file is an ELF by checking the bytes stored at the 1st 4 indexes
    if (ehdr->e_ident[EI_MAG0] != ELFMAG0 || ehdr->e_ident[EI_MAG1] != ELFMAG1 || ehdr->e_ident[EI_MAG2] != ELFMAG2 || ehdr->e_ident[EI_MAG3] != ELFMAG3){
        std::cerr << "The file is not an ELF\n";
        return 1;
    }
    
    // starts from offset and gives the several sections
    const Elf64_Shdr* shdr = reinterpret_cast<const Elf64_Shdr*>(storeRawBytes.data()+ ehdr->e_shoff);

    // retrive the index of text in the byte array 
    const char* shdrIndex = reinterpret_cast<const char*>(shdr[ehdr->e_shstrndx].sh_offset + storeRawBytes.data());
    
    for (size_t i = 0; i < ehdr->e_shnum; ++i){
        std::cout << std::hex 
        << "Name: " << shdrIndex + shdr[i].sh_name 
        << "  Offset: " << shdr[i].sh_offset 
        << "  Address: " << shdr[i].sh_addr 
        << "  Size: " << shdr[i].sh_size << " \n";
    }

    
    return 0;
}
