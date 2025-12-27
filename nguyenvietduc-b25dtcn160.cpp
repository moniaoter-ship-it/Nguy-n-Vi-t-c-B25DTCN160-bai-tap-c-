#include <iostream>
using namespace std;

// ================= SO SANH CHUOI =================
int soSanhChuoi(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return (a[i] == '\0' && b[i] == '\0');
}

// ================= LOP CO SO =================
class Base {
protected:
    char id[20];
public:
    virtual void nhap() = 0;
    virtual void xuat() = 0;
    virtual void inTieuDe() = 0;

    char* getId() {
        return id;
    }
};

// ================= SINH VIEN =================
class Student : public Base {
private:
    char name[50];
    int age;
    char email[50];
    char phone[20];
public:
    void nhap() {
        cout << "Nhap ma sinh vien: ";
        cin >> id;
        cin.ignore();

        cout << "Nhap ten sinh vien: ";
        cin.getline(name, 50);

        cout << "Nhap tuoi: ";
        cin >> age;
        cin.ignore();

        cout << "Nhap email: ";
        cin.getline(email, 50);

        cout << "Nhap so dien thoai: ";
        cin.getline(phone, 20);
    }

    void inTieuDe() {
    	cout << "------------------------------------------------------------------\n";
        cout << "Ma SV\tTen\t\tTuoi\tEmail\t\t\tDien Thoai\n";
        cout << "------------------------------------------------------------------\n";
    }

    void xuat() {
        cout << id << "\t"
             << name << "\t"
             << age << "\t"
             << email << "\t"
             << phone << endl;
    }
};

// ================= LOP HOC =================
class ClassRoom : public Base {
private:
    char name[50];
    char major[50];
    char type[20];
public:
    void nhap() {
        cout << "Nhap ma lop: ";
        cin >> id;
        cin.ignore();

        cout << "Nhap ten lop: ";
        cin.getline(name, 50);

        cout << "Nhap chuyen nganh: ";
        cin.getline(major, 50);

        cout << "Nhap loai lop: ";
        cin.getline(type, 20);
    }

    void inTieuDe() {
    	cout << "------------------------------------------------------------------\n";
        cout << "Ma Lop\tTen Lop\t\tChuyen Nganh\t\tLoai Lop\n";
        cout << "------------------------------------------------------------------\n";
    }

    void xuat() {
        cout << id << "\t"
             << name << "\t"
             << major << "\t"
             << type << endl;
    }
};

// ================= MANAGER =================
class Manager {
private:
    Base* list[100];
    int count;
public:
    Manager() {
        count = 0;
    }

    void them(Base* obj) {
        list[count++] = obj;
        cout << "Them thanh cong!\n";
    }

    void hienThi() {
        if (count == 0) {
            cout << "Danh sach rong!\n";
            return;
        }
        list[0]->inTieuDe();
        for (int i = 0; i < count; i++) {
            list[i]->xuat();
        }
    }

    void xoa() {
        char findId[20];
        cout << "Nhap ma can xoa: ";
        cin >> findId;

        for (int i = 0; i < count; i++) {
            if (soSanhChuoi(list[i]->getId(), findId)) {
                for (int j = i; j < count - 1; j++) {
                    list[j] = list[j + 1];
                }
                count--;
                cout << "Xoa thanh cong!\n";
                return;
            }
        }
        cout << "Khong tim thay!\n";
    }

    void capNhat(Base* obj) {
        char findId[20];
        cout << "Nhap ma can cap nhat: ";
        cin >> findId;

        for (int i = 0; i < count; i++) {
            if (soSanhChuoi(list[i]->getId(), findId)) {
                list[i] = obj;
                cout << "Cap nhat thanh cong!\n";
                return;
            }
        }
        cout << "Khong tim thay!\n";
    }
};

// ================= MENU SINH VIEN =================
void menuSinhVien(Manager& m) {
    int chon;
    do {
        cout << "\n--- QUAN LY SINH VIEN ---\n";
        cout << "1. Hien thi\n";
        cout << "2. Them\n";
        cout << "3. Xoa\n";
        cout << "4. Cap nhat\n";
        cout << "0. Quay lai\n";
        cout << "Chon: ";
        cin >> chon;

        switch (chon) {
        case 1:
            m.hienThi();
            break;
        case 2: {
            Base* s = new Student();
            s->nhap();
            m.them(s);
            break;
        }
        case 3:
            m.xoa();
            break;
        case 4: {
            Base* s = new Student();
            s->nhap();
            m.capNhat(s);
            break;
        }
        }
    } while (chon != 0);
}

// ================= MENU LOP HOC =================
void menuLopHoc(Manager& m) {
    int chon;
    do {
        cout << "\n--- QUAN LY LOP HOC ---\n";
        cout << "1. Hien thi\n";
        cout << "2. Them\n";
        cout << "3. Xoa\n";
        cout << "4. Cap nhat\n";
        cout << "0. Quay lai\n";
        cout << "Chon: ";
        cin >> chon;

        switch (chon) {
        case 1:
            m.hienThi();
            break;
        case 2: {
            Base* c = new ClassRoom();
            c->nhap();
            m.them(c);
            break;
        }
        case 3:
            m.xoa();
            break;
        case 4: {
            Base* c = new ClassRoom();
            c->nhap();
            m.capNhat(c);
            break;
        }
        }
    } while (chon != 0);
}

// ================= MAIN =================
int main() {
    Manager qlSV, qlLH;
    int chon;

    do {
        cout << "\n===== RIKKEI EDU =====\n";
        cout << "1. Quan ly lop hoc\n";
        cout << "2. Quan ly sinh vien\n";
        cout << "0. Thoat\n";
        cout << "\n======================\n";
        cout << "Chon: ";
        cin >> chon;

        if (chon == 1) menuLopHoc(qlLH);
        else if (chon == 2) menuSinhVien(qlSV);

    } while (chon != 0);

    return 0;
}

