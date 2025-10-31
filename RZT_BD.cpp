#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <iostream>
#include <string.h>
#include <ctype.h>

struct rzt {
    char singer[30];
    char name[30];
    char as[30];
    int rate_rzt;
    int rate_user;
    
};

using namespace std;

void vivod_bd(int, struct rzt*, int);
void add_bd(int*, int, struct rzt*, int*);
void delete_bd(int*, struct rzt*, int);
void search_bd(int, struct rzt*, int);
void sorting_bd(int, struct rzt*, int);
void import_bd(int*, int*, struct rzt*, int*);
void export_bd(int*, int*, struct rzt*, int);

void vivod_sort(int, struct rzt*);

void word_search(int,int, struct rzt*);
void as_search(int, struct rzt*);
void numb_search(int,int, struct rzt*);

void word_sorting(int, int, struct rzt*);
void numb_sorting(int, int, struct rzt*);


void main() {
    setlocale(LC_ALL, "Russian");
    int m, n, ei, fl_ei = 0, flag = 0,begin = 0;
    
    n = 1;
    struct rzt rating[100];
    rating[0] = { "OG_Buda", "POX_WAVE", "album", 80, 76 };
    rating[1] = { "CMH", "Antiwrld", "single", 60, 73 };

    printf("Добро пожаловать! Вы находитесь на базе данных по сайту блогера Риса за творчество. Здесь собраны релизы популярных исполнителей и информация по ним.\n");
    
    while (true) {
        printf("Вы находитесь в меню, пожалуйста, выберите, что вы хотите сделать \n");
        printf("0. Выход из базы данных \n");
        printf("1. Вывод базы данных \n");
        printf("2. Ввод базы данных \n");
        printf("3. Добавить релиз \n");
        printf("4. Удалить релиз \n");
        printf("5. Поиск по базе данных \n");
        printf("6. Сортировка по столбцам\n");
        printf("7. Импорт из двоичного файла\n");
        printf("8. Экспорт в двоичный файл\n");
        scanf("%d", &m);
        switch (m) {
        case 0: flag = 1; break;
        case 1: vivod_bd(n, rating,begin); break;
        case 2: add_bd(&n, 0, rating, &begin); break;
        case 3: add_bd(&n, 1, rating, &begin); break;
        case 4: delete_bd(&n, rating, begin); break;
        case 5: search_bd(n, rating, begin); break;
        case 6: sorting_bd(n, rating, begin); break;
        case 7: import_bd(&n, &ei, rating, &begin); break;
        case 8: export_bd(&n, &ei, rating, begin); break;
        default: printf("\n ДУРАК!!!!!! \n \n"); break;
        }

        if (flag == 1) break;
    }
    
   
    
}

void vivod_sort(int i, struct rzt* rate) {
    
    int l, c = 0;

    c = 1;
    l = i;
    while (l / 10 != 0) {
        c++;
        l = l /= 10;
    }

    if ((i + 1) < 10) c = 1;
    else if ((i + 1) > 9 and (i + 1) < 100) c = 2;
    else if ((i + 1) > 99 and (i + 1) < 1000) c = 3;

    printf("|");
    printf("%d", i + 1);
    for (int j = 0; j < (9 - c); j++) {
        printf(" ");
    }
    printf("|");

    printf("%s", rate[i].singer);
    for (int j = 0; j < (15 - strlen(rate[i].singer)); j++) {
        printf(" ");
    }
    printf("|");

    printf("%s", rate[i].name);
    for (int j = 0; j < (18 - strlen(rate[i].name)); j++) {
        printf(" ");
    }
    printf("|");

    printf("%s", rate[i].as);
    for (int j = 0; j < (10 - strlen(rate[i].as)); j++) {
        printf(" ");
    }
    printf("|");

    printf("%d", rate[i].rate_rzt);
    for (int j = 0; j < (16 - 2); j++) {
        printf(" ");
    }
    printf("|");

    printf("%d", rate[i].rate_user);
    for (int j = 0; j < (20 - 2); j++) {
        printf(" ");
    }
    printf("| \n");
}


void vivod_bd(int n, struct rzt* rate, int b) {
    int l, c = 0;
    system("cls");


    if (b == 1) {
        printf("_______________________________________________________________________________________________\n");
        printf("|Номер    |Исполнитель    |Название          |Тип       |Оценка Флома    |Оценка пользователей|\n");


        for (int i = 0; i < n + 1; i++) {

            c = 1;
            l = i;
            while (l / 10 != 0) {
                c++;
                l = l /= 10;
            }

            printf("|");
            printf("%d", i + 1);
            for (int j = 0; j < (9 - c); j++) {
                printf(" ");
            }
            printf("|");

            printf("%s", rate[i].singer);
            for (int j = 0; j < (15 - strlen(rate[i].singer)); j++) {
                printf(" ");
            }
            printf("|");

            printf("%s", rate[i].name);
            for (int j = 0; j < (18 - strlen(rate[i].name)); j++) {
                printf(" ");
            }
            printf("|");

            printf("%s", rate[i].as);
            for (int j = 0; j < (10 - strlen(rate[i].as)); j++) {
                printf(" ");
            }
            printf("|");

            printf("%d", rate[i].rate_rzt);
            for (int j = 0; j < (16 - 2); j++) {
                printf(" ");
            }
            printf("|");

            printf("%d", rate[i].rate_user);
            for (int j = 0; j < (20 - 2); j++) {
                printf(" ");
            }
            printf("| \n");
        }

        printf("-----------------------------------------------------------------------------------------------\n");
        printf("\n");
    }
    else printf("Ни разу не была введена база данных \n");
}


int isdigital(char* l) {
    for (int i = 0; i < strlen(l); i++)
        if (!isdigit(l[i]))
        {
            
            return 0;
        }
    return 1;
}

void add_bd(int*p, int fl, struct rzt* rate, int *b) {
    int n, f, k = 0;
    int flag;
    char l[30];
    char skip[35];
    f = *b;
    if (fl == 0) n = -1;
    else if (fl == 1 and f == 1) n = *p;
    else if (fl == 1 and f == 0) k = 1;
    if (k == 0) {

        while (true) {
            cin.getline(skip, 35);
            n++;
            printf("Пожалуйста, добавьте желаемый релиз \n");

            printf("Введите имя исполнителя: \n");
            cin.getline(rate[n].singer, 30);

            printf("Введите название релиза: \n");
            cin.getline(rate[n].name, 30);
            
            
            while (true) {
                printf("Выберите формат релиза: 1 - альбом, 2 - сингл\n");
                cin.getline(l, 30);
                
                if (isdigital(l)) {
                if (atoi(l) == 1 or atoi(l) == 2) {
                    switch (atoi(l)) {
                    case 1: strcpy(rate[n].as, "album"); break;
                    case 2: strcpy(rate[n].as, "single"); break;

                    }
                    break;
                } printf("Неверно указано значение! Повторите попытку! \n");
                }
                else printf("Неверно указано значение! Повторите попытку! \n");
            }
            while (true) {
                printf("Введите оценку фломастера:\n");
                cin.getline(l, 30);
                if (isdigital(l)) {
                    if (atoi(l) >= 10 and atoi(l) <= 90) {
                        rate[n].rate_rzt = atoi(l); break;
                    }
                    else printf("Неверно указано значение! Повторите попытку! \n");
                }
                else printf("Неверно указано значение! Повторите попытку! \n");
            }
            
            while (true) {
                printf("Введите оценку пользователей:\n");
                cin.getline(l, 30);
                if (isdigital(l)) {
                    if (atoi(l) >= 10 and atoi(l) <= 90) {
                        rate[n].rate_user = atoi(l); break;
                    }
                    else printf("Неверно указано значение! Повторите попытку! \n");
                }
                else printf("Неверно указано значение! Повторите попытку! \n");
            }
            

            printf("Хотите добавить еще один релиз? \n1.Да 2.Нет ");
            scanf("%d", &flag);
            system("cls");
            if (flag == 2) break;
            else if (flag == 1);
            else {
                printf("\n ДУРАК!!!!!! \n \n"); break;
            }

            printf("\n");
            

        }
        *p = n;
        if (f == 0) f = 1;
    }
    else printf("Ни разу не была введена база данных \n");
    *b = f;
}
    

void delete_bd(int* p, struct rzt* rate, int b) {
    int n = *p;
    int m, flag;
    system("cls");
    if (b == 1){
    while (true) {
        vivod_bd(n, rate, b);

        printf("Введите строку, которую хотите удалить ");
        scanf("%d", &m);

        if ((m - 1) == n) {
            strcpy(rate[m - 1].singer, " ");
            strcpy(rate[m - 1].name, " ");
            strcpy(rate[m - 1].as, " ");
            rate[m - 1].rate_rzt = 0;
            rate[m - 1].rate_user = 0;
            n--;
        }
        else if ((m - 1) < n) {
            while ((m - 1)  < n) {
                strcpy(rate[m - 1].singer, rate[m].singer);
                strcpy(rate[m - 1].name, rate[m].name);
                strcpy(rate[m - 1].as, rate[m].as);
                rate[m - 1].rate_rzt = rate[m].rate_rzt;
                rate[m - 1].rate_user = rate[m].rate_user;
                m++;
            }
            n--;
        }
        else if ((m - 1) > n) {
            printf("\n ДУРАК!!!!!! \n \n"); break;
        }

        printf("\n");
        printf("Хотите удалить еще один релиз? \n1.Да 2.Нет ");
        scanf("%d", &flag);
        system("cls");
        if (flag == 2) break;
        else if (flag == 1);
        else {
            printf("\n ДУРАК!!!!!! \n \n"); break;
        }
    }
    *p = n;
    }
    else printf("Ни разу не была введена база данных \n \n");
}


void search_bd(int n, struct rzt* rate, int b) {
    int m;
    system("cls");
    if (b == 1) {
        vivod_bd(n, rate, b);


        printf("Выберите столбец, по которому будет совершаться поиск: \n");
        printf("1 - Исполнитель \n");
        printf("2 - Название \n");
        printf("3 - Тип \n");
        printf("4 - Оценка фломастера \n");
        printf("5 - Оценка пользователей \n");

        scanf("%d", &m);
        switch (m) {
        case 1: word_search(1, n, rate); break;
        case 2: word_search(2, n, rate); break;
        case 3: as_search(n, rate); break;
        case 4: numb_search(1, n, rate); break;
        case 5: numb_search(2, n, rate); break;
        default: printf("\n ДУРАК!!!!!! \n \n"); break;
        }
    } 
    else printf("Ни разу не была введена база данных \n \n");
}
void as_search(int n, struct rzt* rate) {
    int m, c;
    char l[30];
    char skip[30];
    printf("Выберите тип релиза: \n");
    printf("1 - Альбом \n");
    printf("2 - Сингл \n");

    while (true) {
        cin.getline(skip, 30);
        printf("Выберите формат релиза: 1 - альбом, 2 - сингл\n");
        cin.getline(l, 30);

        if (isdigital(l)) {
            if (atoi(l) == 1) {
                system("cls");
                printf("_______________________________________________________________________________________________\n");
                printf("|Номер    |Исполнитель    |Название          |Тип       |Оценка Флома    |Оценка пользователей|\n");

                for (int i = 0; i < n + 1; i++) {
                    if (strcmp(rate[i].as, "album") == 0) vivod_sort(i, rate);
                }

                printf("-----------------------------------------------------------------------------------------------\n");
                printf("\n");
                break;
            }
            else if (atoi(l) == 2) {
                system("cls");
                printf("_______________________________________________________________________________________________\n");
                printf("|Номер    |Исполнитель    |Название          |Тип       |Оценка Флома    |Оценка пользователей|\n");

                for (int i = 0; i < n + 1; i++) {
                    if (strcmp(rate[i].as, "single") == 0) vivod_sort(i, rate);
                }

                printf("-----------------------------------------------------------------------------------------------\n");
                printf("\n");
                break;
            }
            else printf("Неверно указано значение! Повторите попытку! \n");

        }
        else printf("Неверно указано значение! Повторите попытку! \n");
    }
}

void word_search(int fl, int n, struct rzt* rate) {
    char m[100];
    int c;
    char skip[30];
    if (fl == 1) {
        cin.getline(skip,30);
        printf("Выберите исполнителя ");
        cin.getline(m, 100);
        system("cls");
        printf("_______________________________________________________________________________________________\n");
        printf("|Номер    |Исполнитель    |Название          |Тип       |Оценка Флома    |Оценка пользователей|\n");

        for (int i = 0; i < n+1; i++) {
            if (strcmp(rate[i].singer, m) == 0) vivod_sort(i, rate);
        }

        printf("-----------------------------------------------------------------------------------------------\n");
        printf("\n");
    }

    if (fl == 2) {
        cin.getline(skip, 30);
        printf("Выберите название релиза ");
        cin.getline(m, 100);
        system("cls");
        printf("_______________________________________________________________________________________________\n");
        printf("|Номер    |Исполнитель    |Название          |Тип       |Оценка Флома    |Оценка пользователей|\n");

        for (int i = 0; i < n + 1; i++) {
            if (strcmp(rate[i].name, m) == 0) vivod_sort(i, rate);
            
        }

        printf("-----------------------------------------------------------------------------------------------\n");
        printf("\n");
    }
}
void numb_search(int flag, int n, struct rzt* rate) {
    int from, out, c, search, fl = 0;
    char skip[30];
    char from_c[30];
    char out_c[30];
    cin.getline(skip, 30);
    while(true){
    

    printf("Укажите минимальный диапазон (от 10): \n");
        cin.getline(from_c, 30);
        printf("Укажите максимальный диапазон (до 90): \n");
        cin.getline(out_c, 30);

        if (isdigital(from_c) and isdigital(out_c)) {
            from = atoi(from_c);
            out = atoi(out_c);

            if ((from < 10 or from > 90) or (out < 10 or out > 90) or (from > out)) { printf("\nДУРАК!!!!!! \n \n"); fl = 1; }
            else fl = 0;

            if (fl == 0) {
                system("cls");
                printf("_______________________________________________________________________________________________\n");
                printf("|Номер    |Исполнитель    |Название          |Тип       |Оценка Флома    |Оценка пользователей|\n");
                for (int i = 0; i < n + 1; i++) {

                    if (flag == 1) search = rate[i].rate_rzt;
                    else if (flag == 2) search = rate[i].rate_user;

                    if ((search >= from) and (search <= out)) vivod_sort(i, rate);
                }

                printf("-----------------------------------------------------------------------------------------------\n");
                printf("\n");
                break;
            }
        }
        else printf("Неверно указано значение! Повторите попытку! \n");
    }
}


void sorting_bd(int n, struct rzt* rate, int b) {
    int m;
    system("cls");

    if (b == 1) {
        vivod_bd(n, rate, b);


        printf("Выберите столбец, по которому будет совершаться сортировка: \n");
        printf("1 - Исполнитель \n");
        printf("2 - Название \n");
        printf("3 - Тип \n");
        printf("4 - Оценка фломастера \n");
        printf("5 - Оценка пользователей \n");

        scanf("%d", &m);

        switch (m) {
        case 1: word_sorting(1, n, rate); break;
        case 2: word_sorting(2, n, rate); break;
        case 3: word_sorting(3, n, rate); break;
        case 4: numb_sorting(1, n, rate); break;
        case 5: numb_sorting(2, n, rate); break;
        default: printf("\n ДУРАК!!!!!! \n \n"); break;
        }
    }
    else printf("Ни разу не была введена база данных \n \n");
}
void word_sorting(int flag, int n, struct rzt* rate) { 
    int fl, c, rat_us, rat_rzt, m = 0, flag_stupid = 0;
    char name_bd[20];
    char singer_bd[20];
    char as_bd[20];
    struct rzt rat[100];
    for (int i = 0; i < n + 1; i++) rat[i] = rate[i];
    printf("Выберите сортировку: \n1. По возрастанию \n2. По убыванию \n");
    scanf("%d", &fl);

    if (flag == 1) {
        if (fl == 1) {
            for (int i = 0; i <= (n - 1); i++) {
                for (int j = i + 1; j <= n; j++) {
                    m = 0;
                    while (rat[i].singer[m] == rat[j].singer[m]) m++;
                    if (rat[i].singer[m] > rat[j].singer[m]) {

                        rat_rzt = rat[i].rate_rzt;
                        rat[i].rate_rzt = rat[j].rate_rzt;
                        rat[j].rate_rzt = rat_rzt;

                        rat_us = rat[i].rate_user;
                        rat[i].rate_user = rat[j].rate_user;
                        rat[j].rate_user = rat_us;

                        strcpy(name_bd, rat[i].name);
                        strcpy(rat[i].name, rat[j].name);
                        strcpy(rat[j].name, name_bd);

                        strcpy(singer_bd, rat[i].singer);
                        strcpy(rat[i].singer, rat[j].singer);
                        strcpy(rat[j].singer, singer_bd);

                        strcpy(as_bd, rat[i].as);
                        strcpy(rat[i].as, rat[j].as);
                        strcpy(rat[j].as, as_bd);
                    }

                }
            }
        }
        else if (fl == 2) {
            for (int i = 0; i <= (n - 1); i++) {
                for (int j = i + 1; j <= n; j++) {
                    m = 0;
                    while (rat[i].singer[m] == rat[j].singer[m]) m++;
                    if (rat[i].singer[m] < rat[j].singer[m]) {

                        rat_rzt = rat[i].rate_rzt;
                        rat[i].rate_rzt = rat[j].rate_rzt;
                        rat[j].rate_rzt = rat_rzt;

                        rat_us = rat[i].rate_user;
                        rat[i].rate_user = rat[j].rate_user;
                        rat[j].rate_user = rat_us;

                        strcpy(name_bd, rat[i].name);
                        strcpy(rat[i].name, rat[j].name);
                        strcpy(rat[j].name, name_bd);

                        strcpy(singer_bd, rat[i].singer);
                        strcpy(rat[i].singer, rat[j].singer);
                        strcpy(rat[j].singer, singer_bd);

                        strcpy(as_bd, rat[i].as);
                        strcpy(rat[i].as, rat[j].as);
                        strcpy(rat[j].as, as_bd);
                    }

                }
            }
        }
        else { printf("\n ДУРАК!!!!!! \n \n"); flag_stupid = 1; }
    }
    if (flag == 2) {
        if (fl == 1) {
            for (int i = 0; i <= (n - 1); i++) {
                for (int j = i + 1; j <= n; j++) {
                    m = 0;
                    while (rat[i].name[m] == rat[j].name[m]) m++;
                    if (rat[i].name[m] > rat[j].name[m]) {

                        rat_rzt = rat[i].rate_rzt;
                        rat[i].rate_rzt = rat[j].rate_rzt;
                        rat[j].rate_rzt = rat_rzt;

                        rat_us = rat[i].rate_user;
                        rat[i].rate_user = rat[j].rate_user;
                        rat[j].rate_user = rat_us;

                        strcpy(name_bd, rat[i].name);
                        strcpy(rat[i].name, rat[j].name);
                        strcpy(rat[j].name, name_bd);

                        strcpy(singer_bd, rat[i].singer);
                        strcpy(rat[i].singer, rat[j].singer);
                        strcpy(rat[j].singer, singer_bd);

                        strcpy(as_bd, rat[i].as);
                        strcpy(rat[i].as, rat[j].as);
                        strcpy(rat[j].as, as_bd);
                    }

                }
            }
        }
        else if (fl == 2) {
            for (int i = 0; i <= (n - 1); i++) {
                for (int j = i + 1; j <= n; j++) {
                    m = 0;
                    while (rat[i].name[m] == rat[j].name[m]) m++;
                    if (rat[i].name[m] < rat[j].name[m]) {

                        rat_rzt = rat[i].rate_rzt;
                        rat[i].rate_rzt = rat[j].rate_rzt;
                        rat[j].rate_rzt = rat_rzt;

                        rat_us = rat[i].rate_user;
                        rat[i].rate_user = rat[j].rate_user;
                        rat[j].rate_user = rat_us;

                        strcpy(name_bd, rat[i].name);
                        strcpy(rat[i].name, rat[j].name);
                        strcpy(rat[j].name, name_bd);

                        strcpy(singer_bd, rat[i].singer);
                        strcpy(rat[i].singer, rat[j].singer);
                        strcpy(rat[j].singer, singer_bd);

                        strcpy(as_bd, rat[i].as);
                        strcpy(rat[i].as, rat[j].as);
                        strcpy(rat[j].as, as_bd);
                    }

                }
            }
        }
        else { printf("\n ДУРАК!!!!!! \n \n"); system("cls");   flag_stupid = 1; }
    }
    if (flag == 3) {
        if (fl == 1) {
            for (int i = 0; i <= (n - 1); i++) {
                for (int j = i + 1; j <= n; j++) {
                    
                    if (rat[i].as[m] > rat[j].as[m]) {

                        rat_rzt = rat[i].rate_rzt;
                        rat[i].rate_rzt = rat[j].rate_rzt;
                        rat[j].rate_rzt = rat_rzt;

                        rat_us = rat[i].rate_user;
                        rat[i].rate_user = rat[j].rate_user;
                        rat[j].rate_user = rat_us;

                        strcpy(name_bd, rat[i].name);
                        strcpy(rat[i].name, rat[j].name);
                        strcpy(rat[j].name, name_bd);

                        strcpy(singer_bd, rat[i].singer);
                        strcpy(rat[i].singer, rat[j].singer);
                        strcpy(rat[j].singer, singer_bd);

                        strcpy(as_bd, rat[i].as);
                        strcpy(rat[i].as, rat[j].as);
                        strcpy(rat[j].as, as_bd);
                    }

                }
            }
        }
        else if (fl == 2) {
            for (int i = 0; i <= (n - 1); i++) {
                for (int j = i + 1; j <= n; j++) {
                    
                    if (rat[i].as[m] < rat[j].as[m]) {

                        rat_rzt = rat[i].rate_rzt;
                        rat[i].rate_rzt = rat[j].rate_rzt;
                        rat[j].rate_rzt = rat_rzt;

                        rat_us = rat[i].rate_user;
                        rat[i].rate_user = rat[j].rate_user;
                        rat[j].rate_user = rat_us;

                        strcpy(name_bd, rat[i].name);
                        strcpy(rat[i].name, rat[j].name);
                        strcpy(rat[j].name, name_bd);

                        strcpy(singer_bd, rat[i].singer);
                        strcpy(rat[i].singer, rat[j].singer);
                        strcpy(rat[j].singer, singer_bd);

                        strcpy(as_bd, rat[i].as);
                        strcpy(rat[i].as, rat[j].as);
                        strcpy(rat[j].as, as_bd);
                    }

                }
            }
        }
        else { printf("\n ДУРАК!!!!!! \n \n "); system("cls");  flag_stupid = 1; }
    }
    if (flag_stupid == 0) {
        int c = 0;
        system("cls");

        printf("_______________________________________________________________________________________________\n");
        printf("|Номер    |Исполнитель    |Название          |Тип       |Оценка Флома    |Оценка пользователей|\n");


        for (int i = 0; i < n + 1; i++) vivod_sort(i, rat);

        printf("-----------------------------------------------------------------------------------------------\n");
        printf("\n");
    }
}
void numb_sorting(int flag, int n, struct rzt* rate) {
    int fl, c, rat_us,rat_rzt, flag_stupid = 0;
    char name_bd[20];
    char singer_bd[20];
    char as_bd[20];
    struct rzt rat[100];
    for(int i = 0; i < n+1; i++) rat[i] = rate[i];
    printf("Выберите сортировку: \n1. По возрастанию \n2. По убыванию \n");
    scanf("%d", &fl);

    if (flag == 1) {
        if (fl == 1) {
            for (int i = 0; i <= (n-1); i++) {
                for (int j = i + 1; j <= n; j++) {
                    if (rat[i].rate_rzt > rat[j].rate_rzt) {
                        rat_rzt = rat[i].rate_rzt;
                        rat[i].rate_rzt = rat[j].rate_rzt;
                        rat[j].rate_rzt = rat_rzt;

                        rat_us = rat[i].rate_user;
                        rat[i].rate_user = rat[j].rate_user;
                        rat[j].rate_user = rat_us;

                        strcpy(name_bd, rat[i].name);
                        strcpy(rat[i].name, rat[j].name);
                        strcpy(rat[j].name, name_bd);

                        strcpy(singer_bd, rat[i].singer);
                        strcpy(rat[i].singer, rat[j].singer);
                        strcpy(rat[j].singer, singer_bd);

                        strcpy(as_bd, rat[i].as);
                        strcpy(rat[i].as, rat[j].as);
                        strcpy(rat[j].as, as_bd);


                    }

                
                }
            }
            
        }
        else if (fl == 2) {
            for (int i = 0; i <= (n - 1); i++) {
                for (int j = i + 1; j <= n; j++) {
                    if (rat[i].rate_rzt < rat[j].rate_rzt) {
                        rat_rzt = rat[i].rate_rzt;
                        rat[i].rate_rzt = rat[j].rate_rzt;
                        rat[j].rate_rzt = rat_rzt;

                        rat_us = rat[i].rate_user;
                        rat[i].rate_user = rat[j].rate_user;
                        rat[j].rate_user = rat_us;

                        strcpy(name_bd, rat[i].name);
                        strcpy(rat[i].name, rat[j].name);
                        strcpy(rat[j].name, name_bd);

                        strcpy(singer_bd, rat[i].singer);
                        strcpy(rat[i].singer, rat[j].singer);
                        strcpy(rat[j].singer, singer_bd);

                        strcpy(as_bd, rat[i].as);
                        strcpy(rat[i].as, rat[j].as);
                        strcpy(rat[j].as, as_bd);


                    }


                }
            }
           
        }
        else { printf("\n ДУРАК!!!!!! \n \n"); system("cls"); flag_stupid = 1; }
    }

    if (flag == 2) {
        if (fl == 1) {
            for (int i = 0; i <= (n - 1); i++) {
                for (int j = i + 1; j <= n; j++) {
                    if (rat[i].rate_user > rat[j].rate_user) {
                        rat_rzt = rat[i].rate_rzt;
                        rat[i].rate_rzt = rat[j].rate_rzt;
                        rat[j].rate_rzt = rat_rzt;

                        rat_us = rat[i].rate_user;
                        rat[i].rate_user = rat[j].rate_user;
                        rat[j].rate_user = rat_us;

                        strcpy(name_bd, rat[i].name);
                        strcpy(rat[i].name, rat[j].name);
                        strcpy(rat[j].name, name_bd);

                        strcpy(singer_bd, rat[i].singer);
                        strcpy(rat[i].singer, rat[j].singer);
                        strcpy(rat[j].singer, singer_bd);

                        strcpy(as_bd, rat[i].as);
                        strcpy(rat[i].as, rat[j].as);
                        strcpy(rat[j].as, as_bd);


                    }


                }
            }

        }
        else if (fl == 2) {
            for (int i = 0; i <= (n - 1); i++) {
                for (int j = i + 1; j <= n; j++) {
                    if (rat[i].rate_user < rat[j].rate_user) {
                        rat_rzt = rat[i].rate_rzt;
                        rat[i].rate_rzt = rat[j].rate_rzt;
                        rat[j].rate_rzt = rat_rzt;

                        rat_us = rat[i].rate_user;
                        rat[i].rate_user = rat[j].rate_user;
                        rat[j].rate_user = rat_us;

                        strcpy(name_bd, rat[i].name);
                        strcpy(rat[i].name, rat[j].name);
                        strcpy(rat[j].name, name_bd);

                        strcpy(singer_bd, rat[i].singer);
                        strcpy(rat[i].singer, rat[j].singer);
                        strcpy(rat[j].singer, singer_bd);

                        strcpy(as_bd, rat[i].as);
                        strcpy(rat[i].as, rat[j].as);
                        strcpy(rat[j].as, as_bd);


                    }


                }
            }

        }
        else { printf("\n ДУРАК!!!!!! \n \n"); system("cls"); flag_stupid = 1; }
    }
    if (flag_stupid == 0)
    {
        system("cls");
        int c = 0;

        printf("_______________________________________________________________________________________________\n");
        printf("|Номер    |Исполнитель    |Название          |Тип       |Оценка Флома    |Оценка пользователей|\n");


        for (int i = 0; i < n + 1; i++) vivod_sort(i, rat);

        printf("-----------------------------------------------------------------------------------------------\n");
        printf("\n");
    }
}


void import_bd(int* p, int* ei, struct rzt* rate, int *b) {
    int n, c;
    
    system("cls");
        n = *ei;
        struct rzt rat[100];

       
        
        
            FILE* rzt_rate = fopen("rzt.dat", "rb");
            if (rzt_rate == NULL) {
                printf("Не удалось открыть файл для чтения.\n \n");
                return;
            }



            int i = 0;
            while (fread(&rate[i], sizeof(rzt), 1, rzt_rate) == 1) {
                i++;
            }
            n = i;
            fclose(rzt_rate);
            *p = n-1;

        printf("Импорт завершен \n \n");

       

        *b = 1;


}



void export_bd(int* p, int* ei, struct rzt* rate, int b) {
    int n;
    system("cls");
    if (b == 1){
        n = *p;
        
        FILE* rzt_rate = fopen("rzt.dat", "wb");
        if (rzt_rate == NULL) {
            printf("Не удалось открыть файл для экспорта!\n \n");
            return;
        }

        for (int i = 0; i < n+1; i++) {
            
                fwrite(&rate[i], sizeof(rzt), 1, rzt_rate);
            
        }

        fclose(rzt_rate);
        *ei = n;
        printf("Экспорт завершен \n \n");
    }
    else printf("Ни разу не была введена база данных \n \n");
}



