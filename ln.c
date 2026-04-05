#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
    
#define MAX_COUNT_PARTS 4 // максимальное кол-во разбиений в строке (оба флага) 

int Input(char* strIn){ // ввод первой строки
    char c;
    int len = 0;
    while((c = getchar()) != '\n'){
        strIn[len] = c;
        len++;
        if(len % 10 == 0){
            strIn = realloc(strIn, 10 * sizeof(char));
        }
    }

        int count_parts = 0;
    
        int i = 0;
        while(strIn[i] != '\0'){
            if(strIn[i] == ' '){
                count_parts++;
            }
            i++;
        }
        count_parts++;

        if(count_parts < 3 && count_parts > MAX_COUNT_PARTS){
            count_parts = -1;
        }

    if (len == 0 || !(strIn[0] == 'l' && strIn[1] == 'n' && strIn[2] == ' ' && len >= 6 && count_parts != -1) ){len = -1;}

    return len;
}

int LenStr(char* str, int* start, char divider, int mode, char start_char){
// mode == 0; обычный режим, mode == 1 длина от start_char до divider, тогда start_chat == '\n'
    int len = 0;

    while(str[len] != '\0'){
            len++;
    }

    if (mode == 0){
        if(divider == '\0'){
            *start = len;
        }
        else if(*start < len) {
            int real_len = *start;
            while(str[real_len] != divider){
                real_len++;
                mode++;
            }
            len = real_len;
        }
        else{
            printf("Error! Start position is to large!\n");
        }
    }
    else if(mode == 1){
        
        if(*start < len) {
            int real_len = *start;

            while(str[real_len] != start_char){ // сдвигаем до стартового символа
                real_len++;
            }
            *start = real_len + 1;

            if(divider == start_char){real_len++;}
            
            mode = 0;

            while(str[real_len] != divider){
                mode++;
                real_len++;
            }

            len = mode;
        }
        else{
            printf("Error! Start position is to large!\n");
        }
    }


    return len;
}

int Ln(char* str){
    char flag[3] = {'-', 'a', '\0'};
    int flag_ = 0;
    char* file_path = malloc(2 * sizeof(char));
    char* namelink = malloc(2 * sizeof(char));
    
    int i = 0; // итератор строки
    int pos = 0;
    int len_str = LenStr(str, &pos, '\0',0, '\n');
        
    if(str[3] != '-'){ 
        flag[1] = ' '; // случай без флагов
        pos = 2;
    }
    else{
        pos = 5;
        i = 1;
        while(str[2+i] != ' '){ // парсим флаги
            flag[i] = str[3+i];
            i++;
        }
    }
      
    file_path = realloc(file_path, LenStr(str, &pos,' ', 1, ' '));
    i = 0;

    while(str[pos+i] != ' '){ // парсим путь до файла
        file_path[i] = str[pos+i];
        i++;
    }
    pos += i;

    namelink = realloc(namelink, LenStr(str, &pos,'\0', 1,' '));
    i = 0;
    while(str[pos+i] != '\0'){ // парсим название ссылки
        namelink[i] = str[pos+i];
        i++;
    }
     
    if(flag[1] == ' '){
        link(file_path, namelink);
    }
    else if(flag[1] == 's' && flag[2] == ' '){
        symlink(file_path, namelink);
    }
    else if(flag[1] == 'f' && flag[2] == ' '){
        link(file_path, namelink);
        unlink(file_path);
    }
    else if(flag[1] == 'f' && flag[2] == 's' || flag[1] == 's' && flag[2] == 'f'){
        symlink(file_path, namelink);
        unlink(file_path);
    }
    else{
        flag_ = -1; // неправильный флаг
    }

    free(file_path);
    free(namelink);

    return flag_;
}

int main(){
    char* str_in = malloc(2 * sizeof(char));

    if(Input(str_in) != -1){
        Ln(str_in);        
    }
    else{
        printf("Error! To many parametrs\n");
    }

    // отчистка памяти
    free(str_in);
    return 0;
}

// без флага жёсткая ссылка - ещё один способ обратиться к иноду и данным файла, используя другое название
// -s - символическая ссылка
// -f принудительно удалить существующий файл/ссылку перед созданием
