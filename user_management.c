#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define USERNAME_LENGTH 30
#define PASSWORD_LENGTH 30
#define DATA_FILE "users.dat"

typedef struct {
    int id;
    char username[USERNAME_LENGTH];
    char password[PASSWORD_LENGTH];
    int active;
} User;

User users[MAX_USERS];
int userCount = 0;

void loadUsers(void);
void saveUsers(void);
void addUser(void);
void listUsers(void);
void deleteUser(void);
void loginUser(void);
int findUser(const char *username);
void clearInputBuffer(void);

int main(void)
{
    int choice;

    loadUsers();

    while (1) {
        printf("\n=== Legacy User Management System ===\n");
        printf("1. Add User\n");
        printf("2. List Users\n");
        printf("3. Delete User\n");
        printf("4. User Login\n");
        printf("5. Exit\n");
        printf("Select an option: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            clearInputBuffer();
            continue;
        }

        clearInputBuffer();

        switch (choice) {
            case 1:
                addUser();
                break;

            case 2:
                listUsers();
                break;

            case 3:
                deleteUser();
                break;

            case 4:
                loginUser();
                break;

            case 5:
                saveUsers();
                printf("Exiting application.\n");
                return 0;

            default:
                printf("Invalid option.\n");
        }
    }
}

void addUser(void)
{
    User newUser;

    if (userCount >= MAX_USERS) {
        printf("Maximum user limit reached.\n");
        return;
    }

    printf("Enter username: ");
    fgets(newUser.username, sizeof(newUser.username), stdin);
    newUser.username[strcspn(newUser.username, "\n")] = '\0';

    if (strlen(newUser.username) == 0) {
        printf("Username cannot be empty.\n");
        return;
    }

    if (findUser(newUser.username) != -1) {
        printf("Username already exists.\n");
        return;
    }

    printf("Enter password: ");
    fgets(newUser.password, sizeof(newUser.password), stdin);
    newUser.password[strcspn(newUser.password, "\n")] = '\0';

    if (strlen(newUser.password) == 0) {
        printf("Password cannot be empty.\n");
        return;
    }

    newUser.id = userCount + 1;
    newUser.active = 1;

    users[userCount] = newUser;
    userCount++;

    saveUsers();

    printf("User added successfully.\n");
}

void listUsers(void)
{
    int i;

    if (userCount == 0) {
        printf("No users found.\n");
        return;
    }

    printf("\n%-5s %-25s %-10s\n", "ID", "Username", "Status");
    printf("------------------------------------------\n");

    for (i = 0; i < userCount; i++) {
        printf("%-5d %-25s %-10s\n",
               users[i].id,
               users[i].username,
               users[i].active ? "Active" : "Deleted");
    }
}

void deleteUser(void)
{
    char username[USERNAME_LENGTH];
    int index;

    printf("Enter username to delete: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = '\0';

    index = findUser(username);

    if (index == -1) {
        printf("User not found.\n");
        return;
    }

    users[index].active = 0;
    saveUsers();

    printf("User deleted successfully.\n");
}

void loginUser(void)
{
    char username[USERNAME_LENGTH];
    char password[PASSWORD_LENGTH];
    int index;

    printf("Enter username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = '\0';

    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    index = findUser(username);

    if (index == -1 || !users[index].active) {
        printf("Invalid username or password.\n");
        return;
    }

    if (strcmp(users[index].password, password) == 0) {
        printf("Login successful. Welcome, %s!\n", users[index].username);
    } else {
        printf("Invalid username or password.\n");
    }
}

int findUser(const char *username)
{
    int i;

    for (i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0) {
            return i;
        }
    }

    return -1;
}

void saveUsers(void)
{
    FILE *file = fopen(DATA_FILE, "wb");

    if (file == NULL) {
        printf("Unable to save user data.\n");
        return;
    }

    fwrite(&userCount, sizeof(int), 1, file);
    fwrite(users, sizeof(User), userCount, file);

    fclose(file);
}

void loadUsers(void)
{
    FILE *file = fopen(DATA_FILE, "rb");

    if (file == NULL) {
        return;
    }

    if (fread(&userCount, sizeof(int), 1, file) != 1) {
        userCount = 0;
        fclose(file);
        return;
    }

    if (userCount < 0 || userCount > MAX_USERS) {
        userCount = 0;
        fclose(file);
        return;
    }

    fread(users, sizeof(User), userCount, file);
    fclose(file);
}

void clearInputBuffer(void)
{
    int character;

    while ((character = getchar()) != '\n' && character != EOF) {
        /* Clear remaining input */
    }
}
