#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char hoten[30];
    int masv;
    float d1, d2, d3;
} Data;

typedef struct tagNode {
    Data infor;
    struct tagNode *link;
} Node;

typedef struct {
    Node *pHead;
    Node *pTail;
    int spt;
} CLList;

void initList(CLList *L) {
    L->pHead = NULL;
    L->pTail = NULL;
    L->spt = 0;
}

int emptyList(CLList L) {
    return (L.spt == 0);
}

void nhap(Data *x) {
    printf("Nhap ma sv (nhap <= 0 de dung): ");
    scanf("%d", &(x->masv));
    if (x->masv > 0) {
        printf("Nhap ho ten: ");
        getchar();
        fgets(x->hoten, sizeof(x->hoten), stdin);
        if (strlen(x->hoten) > 0 && x->hoten[strlen(x->hoten) - 1] == '\n') {
            x->hoten[strlen(x->hoten) - 1] = '\0';
        }
        printf("Nhap diem mon 1: ");
        scanf("%f", &(x->d1));
        printf("Nhap diem mon 2: ");
        scanf("%f", &(x->d2));
        printf("Nhap diem mon 3: ");
        scanf("%f", &(x->d3));
    }
}

void in(Data x) {
    printf("Ten: %s, Ma: %d, Diem 1: %.2f, Diem 2: %.2f, Diem 3: %.2f\n",
           x.hoten, x.masv, x.d1, x.d2, x.d3);
}

void insert_Head(CLList *L, Data x) {
    Node *pp = (Node *)malloc(sizeof(Node));
    pp->infor = x;

    if (emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
        pp->link = pp; 
    } else {
        pp->link = L->pHead;
        L->pHead = pp;
        L->pTail->link = L->pHead; 
    }
    L->spt++;
}

void insert_Tail(CLList *L, Data x) {
    Node *pp = (Node *)malloc(sizeof(Node));
    pp->infor = x;

    if (emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
        pp->link = pp;
    } else {
        L->pTail->link = pp;
        L->pTail = pp;
        L->pTail->link = L->pHead; 
    }
    L->spt++;
}

void insert_After(CLList *L, Node *q, Data x) {
    if (NULL == q) return;
    Node *pp = (Node *)malloc(sizeof(Node));
    pp->infor = x;
    pp->link = q->link;
    q->link = pp;
    if (q == L->pTail) {
        L->pTail = pp; 
    }
    L->spt++;
}

Node *search_Ma(CLList L, int id) {
    if (emptyList(L)) return NULL;
    Node *pp = L.pHead;
    do {
        if (pp->infor.masv == id) return pp;
        pp = pp->link;
    } while (pp != L.pHead);
    return NULL;
}

Node *search_Ten(CLList L, char name[30]) {
    if (emptyList(L)) return NULL;
    Node *pp = L.pHead;
    do {
        if (strstr(pp->infor.hoten, name) != NULL) return pp;
        pp = pp->link;
    } while (pp != L.pHead);
    return NULL;
}

void del_Head(CLList *L) {
    if (emptyList(*L)) return;
    Node *pp = L->pHead;

    if (L->pHead == L->pTail) { 
        L->pHead = NULL;
        L->pTail = NULL;
    } else {
        L->pHead = pp->link;
        L->pTail->link = L->pHead; 
    }
    free(pp);
    L->spt--;
}

void del_After(CLList *L, Node *q) {
    if (NULL == q || emptyList(*L) || q->link == q) return;
    Node *pp = q->link;

    if (pp == L->pHead) { 
        del_Head(L);
        return;
    }
    if (pp == L->pTail) {
        L->pTail = q;
    }
    q->link = pp->link;
    free(pp);
    L->spt--;
}

void del_K(CLList *L, char K[30]) {
    if (emptyList(*L)) {
        printf("Danh sach dang rong!\n");
        return;
    }
    Node *pp = L->pHead;
    Node *q = L->pTail;
    int found = 0;

    do {
        if (strstr(pp->infor.hoten, K) != NULL) {
            found = 1;
            break;
        }
        q = pp;
        pp = pp->link;
    } while (pp != L->pHead);

    if (!found) {
        printf("Khong tim thay sinh vien co ten \"%s\" de xoa!\n", K);
        return;
    }
    if (pp == L->pHead) {
        del_Head(L);
    } else {
        del_After(L, q);
    }
    printf("Da xoa sinh vien thanh cong!\n");
}

void processList(CLList L) {
    if (emptyList(L)) {
        printf("Danh sach rong!\n");
        return;
    }
    Node *pp = L.pHead;
    printf("\n--- Danh sach sinh vien (DSLK vong, %d SV) ---\n", L.spt);
    do {
        in(pp->infor);
        pp = pp->link;
    } while (pp != L.pHead);
}

void freeList(CLList *L) {
    while (!emptyList(*L)) {
        del_Head(L);
    }
}
int main() {
    CLList L;
    int kt = 0, chon, ma;
    char ten[30];
    Data x;
    Node *q;

    initList(&L);

    do {
        printf("\n===== CHUONG TRINH LAM VIEC VOI DSLK VONG SV =====\n");
        printf("1: Them nut vao dau danh sach\n");
        printf("2: Them nut vao cuoi danh sach\n");
        printf("3: Them nut vao sau mot nut (theo ma SV)\n");
        printf("4: Xoa nut o dau danh sach\n");
        printf("5: Xoa nut o sau mot nut (theo ma SV)\n");
        printf("6: Xoa sinh vien theo ten\n");
        printf("7: Tim kiem sinh vien theo ten\n");
        printf("9: Duyet danh sach\n");
        printf("0: Thoat\n");
        printf("Moi ban chon: ");
        scanf("%d", &chon);

        switch (chon) {
            case 1:
                printf("Nhap thong tin sv can them vao dau:\n");
                nhap(&x);
                if (x.masv > 0) insert_Head(&L, x);
                break;

            case 2:
                printf("Nhap thong tin sv can them vao cuoi:\n");
                nhap(&x);
                if (x.masv > 0) insert_Tail(&L, x);
                break;

            case 3:
                printf("Nhap ma SV cua nut q muon chen vao sau: ");
                scanf("%d", &ma);
                q = search_Ma(L, ma);
                if (q == NULL) {
                    printf("Khong tim thay SV co ma %d!\n", ma);
                } else {
                    printf("Nhap thong tin sv moi can chen:\n");
                    nhap(&x);
                    if (x.masv > 0) insert_After(&L, q, x);
                }
                break;

            case 4:
                if (emptyList(L)) printf("Danh sach dang rong!\n");
                else {
                    del_Head(&L);
                    printf("Da xoa nut dau danh sach!\n");
                }
                break;

            case 5:
                printf("Nhap ma SV cua nut q muon xoa phan tu dung sau no: ");
                scanf("%d", &ma);
                q = search_Ma(L, ma);
                if (q == NULL || q->link == q) {
                    printf("Khong tim thay nut q hoac danh sach chi co 1 phan tu!\n");
                } else {
                    del_After(&L, q);
                    printf("Da xoa nut sau SV co ma %d!\n", ma);
                }
                break;

            case 6:
                printf("Nhap ten sinh vien muon xoa: ");
                getchar();
                fgets(ten, sizeof(ten), stdin);
                if (strlen(ten) > 0 && ten[strlen(ten) - 1] == '\n') {
                    ten[strlen(ten) - 1] = '\0';
                }
                del_K(&L, ten);
                break;

            case 7:
                printf("Nhap ten sinh vien muon tim: ");
                getchar();
                fgets(ten, sizeof(ten), stdin);
                if (strlen(ten) > 0 && ten[strlen(ten) - 1] == '\n') {
                    ten[strlen(ten) - 1] = '\0';
                }
                q = search_Ten(L, ten);
                if (q == NULL) {
                    printf("Khong tim thay sinh vien co ten \"%s\"!\n", ten);
                } else {
                    printf("Tim thay sinh vien:\n");
                    in(q->infor);
                }
                break;

            case 9:
                processList(L);
                break;

            case 0:
                freeList(&L);
                printf("Bye bye\n");
                kt = 1;
                break;

            default:
                printf("Lua chon khong hop le!\n");
        }
    } while (kt == 0);

    return 0;
}
