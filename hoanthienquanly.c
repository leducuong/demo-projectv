#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
struct Date {
    int day, month, year;
};

struct AccountInfo {
    float balance;
    bool status;
};

struct User {
    char userId[20];
    char name[50];
    struct Date dateOfBirth;
    bool gender;
    char phone[11];
    char email[30];
    char username[15];
    char password[15];
    struct AccountInfo account;
};
struct Transaction {
    char transferId[20];
    char receivingTd[10];
    double amount;
    char userId[20];
    char type[20];
    float amountt;
    char date[20];
};
struct User users[100];
int userCount = 0;

struct Transaction transactions[200];
int transactionCount = 0;

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}
// Kiem tra ngay thang nam hop le
bool isValidDate(int day, int month, int year) {
    if (year < 1900 || year > 2100) return false;
    if (month < 1 || month > 12) return false;
    int daysInMonth;
    switch (month) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            daysInMonth = 31; break;
        case 4: case 6: case 9: case 11:
            daysInMonth = 30; break;
        case 2:
            daysInMonth = isLeapYear(year) ? 29 : 28; break;
        default:
            return false;
    }
    return (day >= 1 && day <= daysInMonth);
}
// Kiem tra chuoi chi chua so
bool isAllDigits(char *s) {
    for (int i = 0; s[i] != '\0'; i++) {
        if (!isdigit(s[i])) return false;
    }
    return true;
}
// Kiem tra trung phone/email/username
bool isDuplicate(char *phone, char *email, char *username) {
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].phone, phone) == 0) return true;
        if (strcmp(users[i].email, email) == 0) return true;
        if (strcmp(users[i].username, username) == 0) return true;
    }
    return false;
}
void menu() {
    printf("***Bank Management System Using C***\n");
    printf("         CHOOSE YOUR ROLE           \n");
    printf("====================================\n");
    printf("[1] Admin.\n");
    printf("[2] User.\n");
    printf("[3] Exit the Program.\n");
    printf("====================================\n");
    printf("Nhap lua chon: ");
}
bool logIn() {
    char email[50], password[50];
    const char correctEmail[] = "leduong@gmail.com";
    const char correctPassword[] = "12345";
    printf("***Bank Management System Using C***\n");
    printf("               LOGIN                \n");
    printf("====================================\n");
    printf("Email: ");
    scanf("%s", email);
    printf("Password: ");
    scanf("%s", password);
    printf("====================================\n");

    if (strcmp(email, correctEmail) == 0 && strcmp(password, correctPassword) == 0) {
        printf("Dang nhap thanh cong!\n");
        return true;
    } else {
        printf("Email hoac mat khau khong dung!\n");
        return false;
    }
}

// Menu Admin
void menuAdmin() {
    printf("***Bank Management System Using C***\n");
    printf("                  ADMIN MENU               \n");
    printf("===========================================\n");
    printf("[1] Add A New User.\n");
    printf("[2] Show All Users.\n");
    printf("[3] Show Detail of a User by CCCD.\n");
    printf("[4] Search User by Name.\n");
    printf("[5] Lock/Unlock User by CCCD.\n");
    printf("[6] Edit User Info.\n");
    printf("[7] Show Transaction History.\n");
    printf("[8] Sort usernames alphabetically (a-z).\n");
    printf("[0] Exit Admin Menu.\n");
    printf("===========================================\n");
    printf("Nhap lua chon: ");
}
// =============================== Them nguoi dung ==================================
void addUser() {
    struct User newUser;
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    // Nhập CCCD
    do {
        printf("Nhap CCCD (12 so): ");
        fgets(newUser.userId, sizeof(newUser.userId), stdin);
        newUser.userId[strcspn(newUser.userId, "\n")] = '\0';

        if (strlen(newUser.userId) == 0) {
            printf("Chua nhap CCCD! Moi nhap lai.\n");
            continue;
        }
        if (!isAllDigits(newUser.userId)) {
            printf("CCCD chi duoc chua so! Moi nhap lai.\n");
            continue;
        }
        if (strlen(newUser.userId) != 12) {
            printf("CCCD phai dung 12 so! Moi nhap lai.\n");
            continue;
        }
        bool idExists = false;
        for (int i = 0; i < userCount; i++) {
            if (strcmp(users[i].userId, newUser.userId) == 0) {
                idExists = true;
                break;
            }
        }
        if (idExists) {
            printf("CCCD da ton tai! Moi nhap lai.\n");
        } else break;
    } while (1);
    // Nhập tên
    do {
        printf("Nhap ten nguoi dung: ");
        fgets(newUser.name, sizeof(newUser.name), stdin);
        newUser.name[strcspn(newUser.name, "\n")] = '\0';

        if (strlen(newUser.name) == 0) {
            printf("Chua nhap ten! Moi nhap lai.\n");
            continue;
        }
        bool nameExists = false;
        for (int i = 0; i < userCount; i++) {
            if (strcmp(users[i].name, newUser.name) == 0) {
                nameExists = true;
                break;
            }
        }
        if (nameExists) {
            printf("Ten nguoi dung da ton tai! Moi nhap ten khac.\n");
        } else
            break;
    } while (1);
//============== Ngày Tháng Năm Sinh ===============
    do {
        //Nhập ngày
        char buf[10];
        printf("Nhap ngay sinh (dd): ");
        fgets(buf, sizeof(buf), stdin);
        if (strlen(buf) <= 1) {
            printf("Chua nhap ngay!\n");
            continue;
        }
        newUser.dateOfBirth.day = atoi(buf);
        if (newUser.dateOfBirth.day < 1 || newUser.dateOfBirth.day > 31) {
            printf("Ngay khong hop le (1-31)! Moi nhap lai.\n");
            continue;
        }
        //Nhập tháng
        printf("Nhap thang sinh (mm): ");
        fgets(buf, sizeof(buf), stdin);
        if (strlen(buf) <= 1) {
            printf("Chua nhap thang!\n");
            continue;
        }
        newUser.dateOfBirth.month = atoi(buf);
        if (newUser.dateOfBirth.month < 1 || newUser.dateOfBirth.month > 12) {
            printf("Thang khong hop le (1-12)! Moi nhap lai.\n");
            continue;
        }
        //Nhập năm
        printf("Nhap nam sinh (yyyy): ");
        fgets(buf, sizeof(buf), stdin);
        if (strlen(buf) <= 1) {
            printf("Chua nhap nam!\n");
            continue;
        }
        newUser.dateOfBirth.year = atoi(buf);
        if (newUser.dateOfBirth.year < 1900 || newUser.dateOfBirth.year > 2100) {
            printf("Nam khong hop le (1900-2100)! Moi nhap lai.\n");
            continue;
        }
        //Kiểm tra tổng thể
        if (!isValidDate(newUser.dateOfBirth.day, newUser.dateOfBirth.month, newUser.dateOfBirth.year)) {
            printf("Ngay thang nam sinh khong ton tai (vd: 30/02/2024)! Moi nhap lai.\n");
            continue;
        }
        break;
    } while (1);
    // Giới tính
    do {
        printf("Gioi tinh (1 = Nam, 0 = Nu): ");
        char buf[10]; fgets(buf, sizeof(buf), stdin);
        if (strlen(buf) <= 1) { printf("Chua nhap gioi tinh!\n"); continue; }
        int g = atoi(buf);
        if (g != 0 && g != 1) {
            printf("Chi duoc nhap 0 hoac 1!\n");
        } else {
            newUser.gender = g;
            break;
        }
    } while (1);
    // Số điện thoại
    do {
        printf("So dien thoai (10 so): ");
        fgets(newUser.phone, sizeof(newUser.phone), stdin);
        newUser.phone[strcspn(newUser.phone, "\n")] = '\0';

        if (strlen(newUser.phone) == 0) {
            printf("Chua nhap so dien thoai!\n");
            continue;
        }
        if (strlen(newUser.phone) != 10 || !isAllDigits(newUser.phone)) {
            printf("So dien thoai khong hop le! Moi nhap lai.\n");
            continue;
        }

        bool phoneExists = false;
        for (int i = 0; i < userCount; i++) {
            if (strcmp(users[i].phone, newUser.phone) == 0) {
                phoneExists = true; break;
            }
        }
        if (phoneExists) {
            printf("So dien thoai da ton tai! Moi nhap so khac.\n");
        } else break;
    } while (1);
    // Email
    while ((c = getchar()) != '\n' && c != EOF);
    do {
        printf("Email: ");
        fgets(newUser.email, sizeof(newUser.email), stdin);
        newUser.email[strcspn(newUser.email, "\n")] = '\0';

        if (strlen(newUser.email) == 0) {
            printf("Chua nhap email!\n");
            continue;
        }
        bool emailExists = false;
        for (int i = 0; i < userCount; i++) {
            if (strcmp(users[i].email, newUser.email) == 0) {
                emailExists = true; break;
            }
        }
        if (emailExists) {
            printf("Email da ton tai! Moi nhap email khac.\n");
        } else break;
    } while (1);

    // Username
    do {
        printf("Username login: ");
        fgets(newUser.username, sizeof(newUser.username), stdin);
        newUser.username[strcspn(newUser.username, "\n")] = '\0';

        if (strlen(newUser.username) == 0) {
            printf("Chua nhap username!\n");
            continue;
        }
        bool usernameExists = false;
        for (int i = 0; i < userCount; i++) {
            if (strcmp(users[i].username, newUser.username) == 0) {
                usernameExists = true; break;
            }
        }
        if (usernameExists) {
            printf("Username da ton tai! Moi nhap username khac.\n");
        } else break;
    } while (1);

    // Mặc định mật khẩu = số điện thoại
    strcpy(newUser.password, newUser.phone);
    newUser.account.balance = 0.0;
    newUser.account.status = true;

    users[userCount++] = newUser;
    printf("Them nguoi dung thanh cong! CCCD: %s\n", newUser.userId);
}

// ==================== Hien thi tat ca users ====================
void showAllUsers() {
    if (userCount == 0) {
        printf("Chua co nguoi dung nao!\n");
        return;
    }
    printf("=================================================================================================\n");
    printf("| %-12s | %-15s | %-10s | %-20s | %-10s | %-8s |\n",
           "CCCD", "Name", "Phone", "Email", "Username", "Status");
    printf("=================================================================================================\n");
    for (int i = 0; i < userCount; i++) {
        printf("| %-12s | %-15s | %-10s | %-20s | %-10s | %-8s |\n",
               users[i].userId, users[i].name, users[i].phone, users[i].email,
               users[i].username, users[i].account.status ? "Open" : "Locked");
    }
    printf("=================================================================================================\n");
}
// ==================== Tim kiem theo ten ====================
void searchUserByName() {
    char keyword[50];
    printf("Nhap ten nguoi dung muon tim: ");
    scanf("%s", keyword);
    bool found = false;
    printf("=================================================================================================\n");
    printf("| %-12s | %-15s | %-10s | %-20s | %-10s | %-8s |\n",
           "CCCD", "Name", "Phone", "Email", "Username", "Status");
    printf("=================================================================================================\n");
    for (int i = 0; i < userCount; i++) {
        if (strstr(users[i].name, keyword)) {
            found = true;
            printf("| %-12s | %-15s | %-10s | %-20s | %-10s | %-8s |\n",
                   users[i].userId, users[i].name, users[i].phone, users[i].email,
                   users[i].username, users[i].account.status ? "Open" : "Locked");
        }
    }
    if (!found) {
        printf("Khong tim thay nguoi dung nao!\n");
    } else {
        printf("=================================================================================================\n");
    }
}
// ==================== Tim kiem theo CCCD ====================
void searchUserById() {
    char searchId[20];
    printf("Nhap CCCD nguoi dung muon tim: ");
    scanf("%s", searchId);
    bool found = false;
    for (int i = 0; i < userCount; i++) {
        if (strstr(users[i].userId, searchId)) {
            found = true;
            printf("\n===== USER DETAIL INFORMATION =====\n");
            printf("CCCD       : %s\n", users[i].userId);
            printf("Name       : %s\n", users[i].name);
            printf("Birthday   : %02d/%02d/%04d\n",
                   users[i].dateOfBirth.day,
                   users[i].dateOfBirth.month,
                   users[i].dateOfBirth.year);
            printf("Gender     : %s\n", users[i].gender ? "Male" : "Female");
            printf("Phone      : %s\n", users[i].phone);
            printf("Email      : %s\n", users[i].email);
            printf("Username   : %s\n", users[i].username);
            printf("Balance    : %.2f\n", users[i].account.balance);
            printf("Status     : %s\n", users[i].account.status ? "Open" : "Locked");
            printf("==================================\n");
        }
    }
    if (!found) {
        printf("Khong tim thay nguoi dung voi CCCD %s\n", searchId);
    }
}

// ==================== khóa và mở khóa dữ lệu người dùng ====================
void lockUnlockUser() {
    char searchId[20];
    printf("Nhap CCCD nguoi dung muon lock/unlock: ");
    scanf("%s", searchId);

    bool found = false;
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].userId, searchId) == 0) {
            found = true;
            if (users[i].account.status) {
                users[i].account.status = false;
                printf("Tai khoan CCCD %s da bi khoa!\n", searchId);
            } else {
                users[i].account.status = true;
                printf("Tai khoan CCCD %s da duoc mo khoa!\n", searchId);
            }
            break;
        }
    }
    if (!found) {
        printf("Khong tim thay nguoi dung voi CCCD %s\n", searchId);
    }
}

// ==================== Chỉnh sửa thông tin người dùng ====================
void editUserInfo() {
    char searchId[20];
    printf("Nhap CCCD nguoi dung muon sua thong tin: ");
    scanf("%s", searchId);

    bool found = false;
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].userId, searchId) == 0) {
            found = true;

            int choice;
            while (1) {
                printf("\n===== THONG TIN HIEN TAI =====\n");
                printf("[1]. Name       : %s\n", users[i].name);
                printf("[2]. Phone      : %s\n", users[i].phone);
                printf("[3]. Email      : %s\n", users[i].email);
                printf("[4]. Username   : %s\n", users[i].username);
                printf("[0]. Thoat\n");
                printf("=================================\n");
                printf("Nhap so truong ban muon sua (nhap 0 de thoat): ");
                scanf("%d", &choice);
                getchar();

                if (choice == 0) {
                    printf("Thoat chinh sua thong tin.\n");
                    break;
                }

                char newValue[50];
                switch (choice) {
                    case 1: {
                        printf("Nhap ten moi: ");
                        fgets(newValue, sizeof(newValue), stdin);
                        size_t len = strlen(newValue);
                        if (len > 0 && newValue[len-1] == '\n') newValue[len-1] = '\0';

                        if (strlen(newValue) == 0) {
                            printf("Chua nhap thong tin moi!\n");
                        } else if (strcmp(newValue, users[i].name) == 0) {
                            printf("Ten moi trung voi ten cu!\n");
                        } else {
                            strcpy(users[i].name, newValue);
                            printf("Ten da duoc cap nhat!\n");
                        }
                        break;
                    }
                    case 2: {
                        printf("Nhap so dien thoai moi: ");
                        scanf("%s", newValue);

                        if (strcmp(newValue, users[i].phone) == 0) {
                            printf("So dien thoai moi trung voi cu!\n");
                        } else {
                            bool exists = false;
                            for (int j = 0; j < userCount; j++) {
                                if (j != i && strcmp(users[j].phone, newValue) == 0) {
                                    exists = true; break;
                                }
                            }
                            if (exists) {
                                printf("So dien thoai da ton tai! Moi nhap lai.\n");
                            } else {
                                strcpy(users[i].phone, newValue);
                                printf("So dien thoai da duoc cap nhat!\n");
                            }
                        }
                        break;
                    }
                    case 3: {
                        printf("Nhap email moi: ");
                        scanf("%s", newValue);

                        if (strcmp(newValue, users[i].email) == 0) {
                            printf("Email moi trung voi cu!\n");
                        } else {
                            bool exists = false;
                            for (int j = 0; j < userCount; j++) {
                                if (j != i && strcmp(users[j].email, newValue) == 0) {
                                    exists = true; break;
                                }
                            }
                            if (exists) {
                                printf("Email da ton tai! Moi nhap lai.\n");
                            } else {
                                strcpy(users[i].email, newValue);
                                printf("Email da duoc cap nhat!\n");
                            }
                        }
                        break;
                    }
                    case 4: {
                        printf("Nhap username moi: ");
                        scanf("%s", newValue);

                        if (strcmp(newValue, users[i].username) == 0) {
                            printf("Username moi trung voi cu!\n");
                        } else {
                            bool exists = false;
                            for (int j = 0; j < userCount; j++) {
                                if (j != i && strcmp(users[j].username, newValue) == 0) {
                                    exists = true;
                                    break;
                                }
                            }
                            if (exists) {
                                printf("Username da ton tai! Moi nhap lai.\n");
                            } else {
                                strcpy(users[i].username, newValue);
                                printf("Username da duoc cap nhat!\n");
                            }
                        }
                        break;
                    }
                    default:
                        printf("Lua chon khong hop le!\n");
                }
            }
            break;
        }
    }
    if (!found) {
        printf("Khong tim thay nguoi dung voi CCCD %s\n", searchId);
    }
}
// ==================== kiểm tra lịch sử ====================
void showTransactionHistory() {
    char searchId[20];
    printf("Nhap CCCD nguoi dung muon xem lich su giao dich: ");
    scanf("%s", searchId);

    bool found = false;
    printf("=============================================================\n");
    printf("| %-12s | %-12s | %-10s | %-12s |\n",
            "UserID", "Type", "Amount", "Date");
    printf("=============================================================\n");
    for (int i = 0; i < transactionCount; i++) {
        if (strcmp(transactions[i].userId, searchId) == 0) {
            found = true;
            printf("| %-12s | %-12s | %-10.2f | %-12s |\n",
                    transactions[i].userId,
                    transactions[i].type,
                    transactions[i].amount,
                    transactions[i].date);
        }
    }
    if (!found) {
        printf("Khong tim thay giao dich nao cho nguoi dung voi CCCD %s\n", searchId);
    } else {
        printf("=============================================================\n");
    }
}
// ==================== Sap xep theo ten nguoi dung A -> Z ====================
void SortUsernames() {
    if (userCount == 0) {
        printf("Chua co nguoi dung nao de sap xep!\n");
        return;
    }
    for (int i = 0; i < userCount - 1; i++) {
        for (int j = i + 1; j < userCount; j++) {
            if (strcmp(users[i].name, users[j].name) > 0) {
                struct User temp = users[i];
                users[i] = users[j];
                users[j] = temp;
            }
        }
    }
    printf("Danh sach nguoi dung da duoc sap xep theo ten (A -> Z):\n");
    showAllUsers();
}
// ==================== Menu User ====================
void menuUser() {
    printf("***Bank Management System Using C***\n");
    printf("                  USER MENU                \n");
    printf("===========================================\n");
    printf("[1] Show My Account Info.\n");
    printf("[2] Show My Transaction History.\n");
    printf("[3] Change Password.\n");
    printf("[4] Deposit Money.\n");
    printf("[5] Withdraw Money.\n");
    printf("[6] Transfer Money.\n");
    printf("[7] Edit My Info.\n");
    printf("[8] Show My Transaction History.\n");
    printf("[0] Logout.\n");
    printf("===========================================\n");
    printf("Nhap lua chon: ");
}
// ==================== User login ====================
int logInUser() {
    char username[50], password[50];
    printf("***Bank Management System Using C***\n");
    printf("               USER LOGIN                 \n");
    printf("==========================================\n");
    printf("Username: ");
    getchar();
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = '\0'; // xóa newline

    if (strlen(username) == 0) {
        printf("Ban chua nhap tai khoan!\n");
        return -1;
    }

    // Nhập password
    printf("Password : ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    if (strlen(password) == 0) {
        printf("Ban chua nhap mat khau!\n");
        return -1;
    }
    printf("==========================================\n");
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0 &&
            strcmp(users[i].password, password) == 0) {
            if (!users[i].account.status) {
                printf("Tai khoan hien dang bi khoa, khong the dang nhap!\n");
                return -1;
            }
            printf("Dang nhap thanh cong! Xin chao %s\n", users[i].name);
            return i;
            }
    }
    printf("Thong tin dang nhap khong dung!\n");
    return -1;
}
// ==================== Hiển thị thông tin người dùng ====================
void showUserInfo(int index) {
    printf("\n===== THONG TIN TAI KHOAN CUA BAN =====\n");
    printf("CCCD       : %s\n", users[index].userId);
    printf("Name       : %s\n", users[index].name);
    printf("Birthday   : %02d/%02d/%04d\n",
           users[index].dateOfBirth.day,
           users[index].dateOfBirth.month,
           users[index].dateOfBirth.year);
    printf("Gender     : %s\n", users[index].gender ? "Male" : "Female");
    printf("Phone      : %s\n", users[index].phone);
    printf("Email      : %s\n", users[index].email);
    printf("Username   : %s\n", users[index].username);
    printf("Balance    : %.2f\n", users[index].account.balance);
    printf("Status     : %s\n", users[index].account.status ? "Open" : "Locked");
    printf("=======================================\n");
}
// ==================== Hiển thị lịch sử giao dịch của user ====================
void showUserTransactions(int index) {
    bool found = false;
    printf("=============================================================\n");
    printf("| %-12s | %-12s | %-10s | %-12s |\n",
           "UserID", "Type", "Amount", "Date");
    printf("=============================================================\n");
    for (int i = 0; i < transactionCount; i++) {
        if (strcmp(transactions[i].userId, users[index].userId) == 0) {
            found = true;
            printf("| %-12s | %-12s | %-10.2f | %-12s |\n",
                   transactions[i].userId,
                   transactions[i].type,
                   transactions[i].amount,
                   transactions[i].date);
        }
    }
    if (!found) {
        printf("Khong tim thay giao dich nao cho tai khoan nay!\n");
    } else {
        printf("=============================================================\n");
    }
}

void changePassword(int index) {
    char oldPass[50], newPass[50], confirmPass[50];
    getchar();

    printf("Nhap mat khau cu: ");
    fgets(oldPass, sizeof(oldPass), stdin);
    oldPass[strcspn(oldPass, "\n")] = '\0';

    if (strcmp(oldPass, users[index].password) != 0) {
        printf("Mat khau cu khong dung!\n");
        return;
    }
    printf("Nhap mat khau moi: ");
    fgets(newPass, sizeof(newPass), stdin);
    newPass[strcspn(newPass, "\n")] = '\0';
    if (strlen(newPass) == 0) {
        printf("Mat khau moi khong duoc de trong!\n");
        return;
    }
    printf("Xac nhan lai mat khau moi: ");
    fgets(confirmPass, sizeof(confirmPass), stdin);
    confirmPass[strcspn(confirmPass, "\n")] = '\0';
    if (strcmp(newPass, confirmPass) != 0) {
        printf("Mat khau xac nhan khong khop!\n");
        return;
    }
    strcpy(users[index].password, newPass);
    printf("Doi mat khau thanh cong!\n");
}
// ==================== Ghi lại giao dịch ====================
void recordTransaction(char *userId, char *type, float amount) {
    struct Transaction t;
    strcpy(t.userId, userId);
    strcpy(t.type, type);
    t.amount = amount;
    transactions[transactionCount++] = t;
}
// ==================== Nạp tiền ====================
void depositMoney(int index) {
    float amount;
    printf("Nhap so tien muon nap: ");
    scanf("%f", &amount);

    if (amount <= 0) {
        printf("So tien nap phai lon hon 0!\n");
        return;
    }
    users[index].account.balance += amount;
    recordTransaction(users[index].userId, "Deposit", amount);
    printf("Nap tien thanh cong! So du hien tai: %.2f\n", users[index].account.balance);
}
// ==================== Rút tiền ====================
void withdrawMoney(int index) {
    float amount;
    printf("Nhap so tien muon rut: ");
    scanf("%f", &amount);

    if (amount <= 0) {
        printf("So tien rut phai lon hon 0!\n");
        return;
    }
    if (amount > users[index].account.balance) {
        printf("So du khong du de rut!\n");
        return;
    }
    users[index].account.balance -= amount;
    recordTransaction(users[index].userId, "Withdraw", amount);
    printf("Rut tien thanh cong! So du hien tai: %.2f\n", users[index].account.balance);
}
//===============Chuyển Tiền=============
void transferMoney(int index) {
    char targetId[20];
    float amount;

    printf("Nhap CCCD nguoi nhan: ");
    scanf("%s", targetId);

    int targetIndex = -1;
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].userId,targetId) == 0) {
            targetIndex = i;
            break;
        }
    }
    if (targetIndex == -1) {
        printf("Khong tim thay nguoi nhan voi CCCD %s\n", targetId);
        return;
    }
    if (targetIndex == index) {
        printf("Khong the chuyen tien cho chinh minh!\n");
        return;
    }
    if (!users[targetIndex].account.status) {
        printf("Tai khoan nguoi nhan dang bi khoa!\n");
        return;
    }
    printf("Nhap so tien muon chuyen: ");
    scanf("%f", &amount);

    if (amount <= 0) {
        printf("So tien chuyen phai lon hon 0!\n");
        return;
    }
    if (amount > users[index].account.balance) {
        printf("So du khong du de chuyen!\n");
        return;
    }

    // Trừ tiền người gửi
    users[index].account.balance -= amount;
    recordTransaction(users[index].userId, "Transfer Out", amount);

    // Cộng tiền người nhận
    users[targetIndex].account.balance += amount;
    recordTransaction(users[targetIndex].userId, "Transfer In", amount);

    printf("Chuyen tien thanh cong! So du hien tai: %.2f\n", users[index].account.balance);
}
void editMyInfo(int index) {
    int choice;
    char newValue[50];
    while (1) {
        printf("\n===== SUA THONG TIN CA NHAN =====\n");
        printf("[1]. Name     : %s\n", users[index].name);
        printf("[2]. Phone    : %s\n", users[index].phone);
        printf("[3]. Email    : %s\n", users[index].email);
        printf("[4]. Username : %s\n", users[index].username);
        printf("[0]. Exit\n");
        printf("=================================\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 0) break;

        switch (choice) {
            case 1:
                printf("Nhap ten moi: ");
                fgets(newValue, sizeof(newValue), stdin);
                newValue[strcspn(newValue, "\n")] = '\0';
                if (strlen(newValue) == 0) {
                    printf("Ten khong duoc de trong!\n");
                } else {
                    strcpy(users[index].name, newValue);
                    printf("Cap nhat ten thanh cong!\n");
                }
                break;

            case 2:
                printf("Nhap so dien thoai moi (10 so): ");
                fgets(newValue, sizeof(newValue), stdin);
                newValue[strcspn(newValue, "\n")] = '\0';

                if (strlen(newValue) != 10 || !isAllDigits(newValue)) {
                    printf("So dien thoai khong hop le!\n");
                    break;
                }

                // Kiểm tra trùng số
                bool phoneExists = false;
                for (int j = 0; j < userCount; j++) {
                    if (j != index && strcmp(users[j].phone, newValue) == 0) {
                        phoneExists = true;
                        break;
                    }
                }
                if (phoneExists) {
                    printf("So dien thoai da ton tai! Moi nhap so khac.\n");
                    break;
                }

                // Cập nhật số điện thoại và mật khẩu
                strcpy(users[index].phone, newValue);
                strcpy(users[index].password, newValue);
                printf("Cap nhat so dien thoai thanh cong!\n");
                printf("Mat khau moi cua ban chinh la so dien thoai vua nhap.\n");
                break;

            case 3:
                printf("Nhap email moi: ");
                fgets(newValue, sizeof(newValue), stdin);
                newValue[strcspn(newValue, "\n")] = '\0';
                if (strlen(newValue) == 0) {
                    printf("Email khong duoc de trong!\n");
                } else {
                    strcpy(users[index].email, newValue);
                    printf("Cap nhat email thanh cong!\n");
                }
                break;

            case 4:
                printf("Nhap username login moi: ");
                fgets(newValue, sizeof(newValue), stdin);
                newValue[strcspn(newValue, "\n")] = '\0';

                if (strlen(newValue) == 0) {
                    printf("Username khong duoc de trong!\n");
                    break;
                }

                bool exists = false;
                for (int j = 0; j < userCount; j++) {
                    if (j != index && strcmp(users[j].username, newValue) == 0) {
                        exists = true;
                        break;
                    }
                }

                if (exists) {
                    printf("Username da ton tai! Moi nhap ten khac.\n");
                } else {
                    strcpy(users[index].username, newValue);
                    printf("Cap nhat username thanh cong!\n");
                }
                break;

            default:
                printf("Lua chon khong hop le!\n");
        }
    }
}

// ==================== Hiển thị lịch sử giao dịch của user ====================
void showMyTransactionHistory(int index) {
    bool found = false;
    printf("=============================================================\n");
    printf("| %-12s | %-12s | %-10s | %-12s |\n",
           "UserID", "Type", "Amount", "Date");
    printf("=============================================================\n");
    for (int i = 0; i < transactionCount; i++) {
        if (strcmp(transactions[i].userId, users[index].userId) == 0) {
            found = true;
            printf("| %-12s | %-12s | %-10.2f | %-12s |\n",
                   transactions[i].userId,
                   transactions[i].type,
                   transactions[i].amount,
                   transactions[i].date);
        }
    }
    if (!found) {
        printf("Khong tim thay giao dich nao cho tai khoan nay!\n");
    } else {
        printf("=============================================================\n");
    }
}
// ==================== MAIN ====================
int main(void) {
    int choice;
    do {
        menu();
        scanf("%d", &choice);
        switch (choice) {
            case 1: { // Admin
                if (!logIn()) break;
                int adminChoice;
                do {
                    menuAdmin();
                    scanf("%d", &adminChoice);
                    switch(adminChoice) {
                        case 1:
                            addUser();
                            break;
                        case 2:
                            showAllUsers();
                            break;
                        case 3:
                            searchUserById();
                            break;
                        case 4:
                            searchUserByName();
                            break;
                        case 5:
                            lockUnlockUser();
                            break;
                        case 6:
                            editUserInfo();
                            break;
                        case 7:
                            showTransactionHistory();
                            break;
                        case 8:
                            SortUsernames();
                            break;
                        case 0:
                            printf("Thoat menu quan tri...\n");
                            break;
                        default:
                            printf("Lua chon khong hop le!\n");
                    }
                } while(adminChoice != 0);
                break;
            }
            case 2: { // User
                int index = logInUser();
                if (index == -1) break;
                int userChoice;
                do {
                    menuUser();
                    scanf("%d", &userChoice);
                    switch (userChoice) {
                        case 1:
                            showUserInfo(index);
                            break;
                        case 2:
                            showUserTransactions(index);
                            break;
                        case 3:
                            changePassword(index);
                            break;
                        case 4:
                            depositMoney(index);
                            break;
                        case 5:
                            withdrawMoney(index);
                            break;
                        case 6:
                            transferMoney(index);
                            break;
                        case 7:
                            editMyInfo(index);
                            break;
                        case 8:
                            showMyTransactionHistory(index);
                            break;
                        case 0:
                            printf("Dang xuat thanh cong!\n");
                            break;
                        default:
                            printf("Lua chon khong hop le!\n");
                    }
                } while (userChoice != 0);
                break;
            }
            case 3:
                printf("Thoat chuong trinh...\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }
    } while(choice != 3);
    return 0;
}
