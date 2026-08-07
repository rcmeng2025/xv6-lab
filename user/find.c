#include "kernel/types.h"
#include "kernel/fs.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"
#include "kernel/param.h"

void
find(char *path, char *filename, int ex, char *argv[], int argc){
  char buf[512], *p;
  int fd;
  struct dirent de;
  struct stat st;

  if((fd = open(path, O_RDONLY)) < 0){
    fprintf(2, "find: cannot open %s\n", path);
    return;
  }

  if(fstat(fd, &st) < 0){
    fprintf(2, "find: cannot stat %s\n", path);
    close(fd);
    return;
  }
  if(st.type == T_FILE){
    char *pp = path + strlen(path);
    while (pp > path){
      pp--;
      if (*pp == '/'){
        pp++;
        break;
        }
      }
    if (strcmp(pp, filename) == 0){
      printf("%s\n", path);
      close(fd);
      return;
    }
  }
  if(st.type != T_DIR){
    fprintf(2, "find: %s is not a dir\n", path);
    close(fd);
    return;
  }

  if(strlen(path) + 1 + DIRSIZ + 1 > sizeof buf){
    printf("find: path too long\n");
    close(fd);
    return;
  }
  strcpy(buf, path);
  p = buf+strlen(buf);
  *p++ = '/';
  while(read(fd, &de, sizeof(de)) == sizeof(de)){
    if (strcmp(".", de.name) == 0|| strcmp("..", de.name) == 0)
      continue;
    if(de.inum == 0)
      continue;
    memmove(p, de.name, DIRSIZ);
    p[DIRSIZ] = 0;
    if(stat(buf, &st) < 0){
        printf("find: cannot stat %s\n", buf);
        continue;
    }
    if(strcmp(de.name, filename) == 0){
      if (ex){
        if (fork() == 0){
          char *rargv[MAXARG];
          int i;
          for (i=0; argc>4; i++,argc--)
            rargv[i] = argv[i+4];
          rargv[i] = buf;
          exec(rargv[0], rargv);
          exit(0);
        }else{
          wait(0);
        }
      }else{
        printf("%s\n", buf);
      }
    }
    if(st.type == T_DIR){
      find(buf, filename, ex, argv, argc);
    }
  }
  close(fd);
}

int
main(int argc, char *argv[])
{
  int ex = 0;
  if (strcmp(argv[3], "-exec") == 0){
    ex = 1;
  }
  find(argv[1], argv[2], ex,  argv, argc);
  exit(0);
}