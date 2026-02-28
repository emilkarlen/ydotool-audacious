#include <unistd.h>


const char* trg = "/usr/bin/ydotool";

const char s[] = { 0x2a, 0x28 , 0x3e, 0 };

int main(int argc, char** argv)
{
  execl(trg, trg, "type", s, (char*) NULL);
}
