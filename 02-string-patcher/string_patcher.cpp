#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <elf.h>
#include <string_view>

int main(int argc, char* argv[])
{
    if(argc != 2){
        std::cerr << "Usage: " << argv[0] << "<filename>";
        return 1;
    }

    std::ifstream getInput(argv[1], std::ios::binary | std::ios::ate);

    if(!getInput){
        std::cerr << "Cannot read the file\n";
        return 1;
    }

    auto size = getInput.tellg();
    std::vector<uint8_t> storeRawBytes(size);

    getInput.seekg(0, std::ios::beg);
    getInput.read(reinterpret_cast<char*>(storeRawBytes.data()), size);

    // store in elf header starting from 0
    Elf64_Ehdr* ehdr = reinterpret_cast<Elf64_Ehdr*>(storeRawBytes.data());

    if (ehdr->e_ident[EI_MAG0] != ELFMAG0 || ehdr->e_ident[EI_MAG1] != ELFMAG1 || ehdr->e_ident[EI_MAG2] != ELFMAG2 || ehdr->e_ident[EI_MAG3] != ELFMAG3){
        std::cerr << "File is not a valid ELF\n";
        return 1;
    }

    // section header starting from offset
    Elf64_Shdr* shdr = reinterpret_cast<Elf64_Shdr*>(storeRawBytes.data() + ehdr->e_shoff);
    char* shdrIdx = reinterpret_cast<char*>(shdr[ehdr->e_shstrndx].sh_offset + storeRawBytes.data());

    size_t rodataIdx{};

    // get the index at which .rodata starts
    for (size_t i = 0; i < ehdr->e_shnum; ++i){
        if ((static_cast<std::string_view>(shdrIdx + shdr[i].sh_name)) == ".rodata"){
            rodataIdx = i;
        }
    }

    // offset of rodata section
    size_t rodataOffset = shdr[rodataIdx].sh_offset;
    // get the range of bytes till where .rodata is stored 
    size_t rodataRange = shdr[rodataIdx].sh_offset + shdr[rodataIdx].sh_size;
    
    // store the entire string of characters in rodata section
    std::string_view rodataView(reinterpret_cast<char*>(&storeRawBytes[rodataOffset]), shdr[rodataIdx].sh_size);

    // the string we need to find
    std::string requiredString{"Hello World!"};

    // find the index where the required string starts in the rodata
    size_t textIdx = rodataView.find(requiredString);

    // if the the string does not exist in rodata npos is returned 
    if (textIdx == std::string_view::npos){
        std::cerr << "string not found in the program\n";
        return 1;
    }
    
    // loop through array xor each character to encrypt before printing
    for(size_t i = 0; i < requiredString.size(); ++i){
        // offset gives index where rodata starts added by textidx which gives where the text index starts
        storeRawBytes[i + rodataOffset + textIdx] ^= 0x55;
    }
    
    // output the new elf
    std::ofstream output("hellowarudo_patched", std::ios::binary);

    if (!output){
        std::cerr << "Failed to output";
        return 1;
    }

    output.write(reinterpret_cast<const char*>(storeRawBytes.data()), storeRawBytes.size());
    
    return 0;

}
