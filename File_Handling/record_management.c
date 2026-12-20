#include <stdio.h>

int add(int choice)
{
    FILE *fp;
    int roll;
    char name[30];

    printf("ENTER ROLL NUMBER : ");
    scanf("%d", &roll);

    printf("ENTER NAME : ");
    scanf("%29s", name);

    fp = fopen("students.txt", "a");

    if(fp == NULL){
        printf("NO FILE FOUND");
        return 0;
    }

    fprintf(fp, "%d %s\n", roll, name);

    printf("Student added successfully!\n");

    fclose(fp);
    return 0;
}


int delete(int choice)
{
    FILE *fp, *ft;
    int roll, froll, found = 0;
    char name[30];

    fp = fopen("students.txt", "r");

    if(fp == NULL){
        printf("NO FILE FOUND");
        return 0;
    }

    ft = fopen("temp.txt", "w");

    if(ft == NULL){
        fclose(fp);
        return 0;
    }

    printf("ENTER ROLL NO. TO DELETE : ");
    scanf("%d", &roll);

    int result = fscanf(fp, "%d %29s", &froll, name);

    while(result == 2){

        if(froll != roll){
            fprintf(ft, "%d %s\n", froll, name);
        }
        else{
            found = 1;
        }

        result = fscanf(fp, "%d %29s", &froll, name);
    }

    fclose(fp);
    fclose(ft);

    if(found == 1){

        if(remove("students.txt") != 0){
            printf("ERROR DELETING FILE\n");
            return 0;
        }

        if(rename("temp.txt", "students.txt") != 0){
            printf("ERROR RENAMING FILE\n");
            return 0;
        }

        printf("RECORD DELETED\n");
    }
    else{
        remove("temp.txt");
        printf("RECORD NOT FOUND\n");
    }

    return 0;
}


int modify(int choice)
{
    FILE *fp, *ft;
    int roll, froll, found = 0;
    char name[30], newname[30];

    fp = fopen("students.txt", "r");

    if(fp == NULL){
        printf("NO FILE FOUND");
        return 0;
    }

    ft = fopen("temp.txt", "w");

    if(ft == NULL){
        fclose(fp);
        return 0;
    }

    printf("ENTER ROLL NO. TO MODIFY : ");
    scanf("%d", &roll);

    int result = fscanf(fp, "%d %29s", &froll, name);

    while(result == 2){

        if(froll == roll){

            printf("ENTER NEW NAME : ");
            scanf("%29s", newname);

            fprintf(ft, "%d %s\n", froll, newname);
            found = 1;
        }
        else{
            fprintf(ft, "%d %s\n", froll, name);
        }

        result = fscanf(fp, "%d %29s", &froll, name);
    }

    fclose(fp);
    fclose(ft);

    if(found == 1){

        if(remove("students.txt") != 0){
            printf("ERROR UPDATING FILE\n");
            return 0;
        }

        if(rename("temp.txt", "students.txt") != 0){
            printf("ERROR RENAMING FILE\n");
            return 0;
        }

        printf("RECORD MODIFIED\n");
    }
    else{
        remove("temp.txt");
        printf("RECORD NOT FOUND\n");
    }

    return 0;
}


int search(int choice)
{
    FILE *fp;
    int roll, froll, found = 0;
    char name[30];

    printf("ENTER ROLL NUMBER : ");
    scanf("%d", &roll);

    fp = fopen("students.txt", "r");

    if(fp == NULL){
        printf("FILE NOT FOUND");
        return 0;
    }

    int result = fscanf(fp, "%d %29s", &froll, name);

    while(result == 2){

        if(froll == roll){
            printf("STUDENT FOUND\n");
            printf("STUDENT ROLL NUMBER : %d\n", froll);
            printf("STUDENT NAME : %s\n", name);

            found = 1;
            break;
        }

        result = fscanf(fp, "%d %29s", &froll, name);
    }

    if(found == 0){
        printf("STUDENT NOT FOUND\n");
    }

    fclose(fp);
    return 0;
}


int main(){
    int choice;

    printf("1. ADD\n");
    printf("2. DELETE\n");
    printf("3. MODIFY\n");
    printf("4. SEARCH\n");

    printf("ENTER 1,2,3 OR 4 : ");
    scanf("%d", &choice);

    if(choice == 1){
        add(choice);
    }
    else if(choice == 2){
        delete(choice);
    }
    else if(choice == 3){
        modify(choice);
    }
    else if(choice == 4){
        search(choice);
    }
    else{
        printf("INVALID CHOICE");
        return 0;
    }
    return 0;
}
