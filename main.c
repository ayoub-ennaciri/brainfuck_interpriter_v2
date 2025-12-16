#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include <fcntl.h>
#include<string.h>

int initSetUp()
{
    int fdOutCode = open("brain.c", O_WRONLY | O_CREAT , 0644);
	if (fdOutCode < 0) {
		perror("r1");
		exit(1);
	}
    ftruncate(fdOutCode, 0);


    char  *buff = "#include<stdlib.h>\n#include<unistd.h>\n\nint main(){\n"; 
    write(fdOutCode, buff, strlen(buff));
    buff = "void *programBuff = calloc(3000,1);\n"; 
    write(fdOutCode, buff, strlen(buff));
    buff = "void *copy = programBuff;\n\n"; 
    write(fdOutCode, buff, strlen(buff));
	close(fdOutCode);
    return fdOutCode;
}

int main (int argc, char **argv)
{
    // checking the number of arguments
    // if(argc != 2) printf("invalid number of arguments"); 
    printf("argv : %s\n",argv[1]);
    // *include stdlib , allocat buffer
    int fdOutCode = initSetUp();

    // *open brainfuck code 
    char *buff = NULL;
    int fdBrainCode = open(argv[1], O_RDWR | O_CREAT );
    if (fdBrainCode < 0) {
        perror("r1");
        printf("file not found\n");
        exit(1);
    }

    // *open output file c code 
    fdOutCode = open("brain.c", O_WRONLY| O_APPEND | O_CREAT , 0644);
	if (fdOutCode < 0) {
		perror("r1");
        printf("cannot creat output file\n");
		exit(1);
	}

    // *buffer for writing to outfile 
    char *outBuff = NULL;

    // *buffer for reading braincode 
    char codeBuff[2];
    codeBuff[0]  = 0;
    codeBuff[1]  = 0;
    
    // *raed byte by byte 
    
    

    while (read(fdBrainCode,codeBuff,1) > 0)
    {   
        printf("read code : %s\n",codeBuff);
        switch (*codeBuff)
        {
        case '+':
            outBuff = "*(char *)programBuff += 1;\n";
            write(fdOutCode,outBuff,strlen(outBuff));
            break;
        case '-':
            outBuff = "*(char *)programBuff -= 1;\n";
            write(fdOutCode,outBuff,strlen(outBuff));
            break;
        case '>':
            outBuff = "(char *)programBuff++;\n";
            write(fdOutCode,outBuff,strlen(outBuff));
            break;
        case '<':
            outBuff = "*(char *)programBuff--;\n";
            write(fdOutCode,outBuff,strlen(outBuff));
            break;
        case '[':
            outBuff = "while(*(char *)programBuff)\n{\n\n";
            write(fdOutCode,outBuff,strlen(outBuff));
            break;
        case ']':
            outBuff = "\n}\n";
            write(fdOutCode,outBuff,strlen(outBuff));
            break;
        case '.':
            outBuff = "write(1,(char *)programBuff,1);";
            write(fdOutCode,outBuff,strlen(outBuff));
            break;
        case ',':
            outBuff = "read(STDIN_FILENO,programBuff,1);\n";
            write(fdOutCode,outBuff,strlen(outBuff));
            break;
        
        default:
            break;
        }
    }
    
    outBuff = "\n\nfree(copy);";
    write(fdOutCode,outBuff,strlen(outBuff));

    outBuff = "\nreturn 0;\n}";
    write(fdOutCode,outBuff,strlen(outBuff));

    close(fdBrainCode);
	close(fdOutCode);
    // fdOutCode = open("brain.c",O_CREAT,O_APPEND);
    // buff = "void *program = calloc(30000,1);\n";
    // i = 0;

    // while (buff[i])
    // {
    //     write(fdOutCode,&buff[i],1);
    //     i++;
    // }

    // close(fdOutCode);

    // while (read(Bprogram,progBuff,1))
    // {
    //     switch (*progBuff)
    //     {
    //     case '+':
    //         fputs("*(char *)program +=1;\n",outC);
    //         break;
    //     case '-':
    //         fputs("*(char *)program -=1;\n",outC);
    //         break;
    //     case '>':
    //         fputs("program++ ;\n",outC);
    //         break;
    //     case '<':

    //         fputs("program-- ;\n",outC);
    //         break;
    //     default:
    //         break;
    //     }
    // }




    return 0;
}

