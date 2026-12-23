#include <iostream>
#include <cstdint>
#include <array>
#include <sys/mman.h>

int main()
{
    // store the displayed bytes in an 8 bit array
    std::array<uint8_t, 8> byteArray{ 0xF3, 0x0F, 0x01E, 0xFA, 0x8D, 0x04, 0x37, 0xC3};

    // loop through the array and encrypt it
    for (size_t i = 0; i < sizeof(byteArray); ++i) {
        byteArray[i] ^= 0x55;
    }

    // mem stores a memory page which can be read or written
    void *mem = mmap(nullptr, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (mem == MAP_FAILED) return 1;

    uint8_t *page = static_cast<uint8_t*>(mem);

    // loop through the encrypted array and put the elements in the memory page while decrypting them using 0x55
    for (size_t i = 0; i <sizeof(byteArray); ++i) {
        page[i] = byteArray[i] ^ 0x55;
    }

    // use mprotect to give execute permissions
    if (mprotect(mem, 4096, PROT_READ | PROT_EXEC) == -1) {
        // hand back the memory page to kernel
        munmap(mem, 4096);
        return -1;
    }

    // function pointer to execute the raw bytes of function
    using Addfn =  int(*)(int, int);
    Addfn fn =  reinterpret_cast<Addfn>(mem);
    int result = fn(3,4);
    std::cout << result;
    
    return 0;
}
