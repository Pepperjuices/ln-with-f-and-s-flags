FLAGS = -Wall -Wextra -Werror -std=c11

all: comp
  
comp:
  gcc $(FLAGS) ln.c -o a

deb:
  gcc -g $(FLAGS) ln.c -o a
  gdb ./a

clean:
  rm *.o *.ou
