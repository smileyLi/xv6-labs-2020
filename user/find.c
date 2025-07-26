#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "kernel/fs.h"
#include "kernel/stat.h"
#include "user/user.h"

char *getfilename(char* filepath) {
    char* pre = 0;
    char* current = filepath;
    while((current = strchr(current, '/')) != 0) {
        pre = current;
        current++;
    }
    return pre;
}

void find(char* filepath, char* targetname) {
    char buf[512], *p;
    int fd;
    struct dirent de;
    struct stat st;

    if((fd = open(filepath, 0)) < 0) {
        fprintf(2, "find: cannot open %s\n", filepath);
        return;
    }

    if(fstat(fd, &st) < 0) {
        fprintf(2, "find: cannot stat %s\n", filepath);
        close(fd);
        return;
    }

    switch(st.type) {
        case T_DIR:
            if(strlen(filepath) + 1 + DIRSIZ + 1 > sizeof(buf)) {
                printf("find: path too long\n");
                close(fd);
                break;
            }
            
            int path_len = strlen(filepath);
            memcpy(buf, filepath, path_len);
            buf[path_len] = '/';
            p = buf + path_len + 1;
            
            while(read(fd, &de, sizeof(de)) == sizeof(de)) {
                if(de.inum == 0 || strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
                    continue;
                    
                memcpy(p, de.name, DIRSIZ);
                p[DIRSIZ] = 0;
                
                // 检查当前条目是否匹配
                if(strcmp(de.name, targetname) == 0) {
                    printf("%s\n", buf);
                }
                
                find(buf, targetname);
            }
            close(fd);
            break;
            
        case T_FILE:
        case T_DEVICE: {
            char *filename = getfilename(filepath);
            if(filename == 0) {
                if(strcmp(filepath, targetname) == 0)
                    printf("%s\n", filepath);
            } else {
                if(strcmp(filename + 1, targetname) == 0) 
                    printf("%s\n", filepath);
            }
            close(fd);
            break;
        }
    }
}

int main(int argc, char* argv[]) {
    if(argc != 3) {
        fprintf(2, "Usage: find <directory> <filename>\n");
        exit(1);
    }
    find(argv[1], argv[2]);
    exit(0);
}