#include "DS.h"

/* Шинэ зангилаа үүсгэх туслах функц */
static Elm *new_elm(Student x)
{
        Elm *e = (Elm *)malloc(sizeof(Elm));
        if (e == NULL) {
                fprintf(stderr, "Memory allocation failed\n");
                exit(1);
        }
        e->x = x;
        e->next = NULL;
        return e;
}

/* p-ийн зааж буй List-д x утгыг төгсгөлд хийнэ */
void l_push_back(List *p, Student x)
{
        Elm *e = new_elm(x);
        if (p->tail == NULL) {
                p->head = e;
                p->tail = e;
        } else {
                p->tail->next = e;
                p->tail = e;
        }
        p->len++;
}

/* p-ийн зааж буй List-д x утгыг эхэнд хийнэ
   Бүх элементүүд нэг нэг байрлал хойшилно.
 */
void l_push_front(List *p, Student x)
{
        Elm *e = new_elm(x);
        e->next = p->head;
        p->head = e;
        if (p->tail == NULL)
                p->tail = e;
        p->len++;
}

/*
  p-ийн зааж буй List-д x утгыг pos байрлалд хийнэ
  pos болон түүнээс хойшхи элементүүд нэг байрлал ухарна.
  Тухайн байрлал List-ийн сүүлийн индексээс их бол төгсгөлд орно.
 */
void l_insert(List *p, Student x, int pos)
{
        Elm *prev;
        Elm *e;
        int i;

        if (pos <= 0) {
                l_push_front(p, x);
                return;
        }
        if (pos >= p->len) {
                l_push_back(p, x);
                return;
        }

        /* 0 < pos < len: (pos - 1)-р байрлалын зангилааны дараа оруулна */
        prev = p->head;
        for (i = 0; i < pos - 1; i++)
                prev = prev->next;

        e = new_elm(x);
        e->next = prev->next;
        prev->next = e;
        p->len++;
}


/*
  p-ийн зааж буй List-н эхлэлээс гаргана.
  List-ийн бүх элементүүд нэг нэг байрлал урагшилна
 */
void l_pop_front(List *p)
{
        Elm *e;

        if (p->head == NULL)
                return;

        e = p->head;
        p->head = e->next;
        if (p->head == NULL)
                p->tail = NULL;
        free(e);
        p->len--;
}

/* p-ийн зааж буй List-н төгсгөлөөс гаргана */
void l_pop_back(List *p)
{
        Elm *prev;

        if (p->head == NULL)
                return;

        if (p->head == p->tail) {
                free(p->head);
                p->head = NULL;
                p->tail = NULL;
                p->len = 0;
                return;
        }

        prev = p->head;
        while (prev->next != p->tail)
                prev = prev->next;

        free(p->tail);
        prev->next = NULL;
        p->tail = prev;
        p->len--;
}

/* p-ийн зааж буй List-н pos байрлалаас гаргана.
   pos болон түүнээс хойшхи элементүүд нэг байрлал урагшилна.
   pos байрлалаас гарах боломжгүй бол юу ч хийхгүй.
 */
void l_erase(List *p, int pos)
{
        Elm *prev;
        Elm *e;
        int i;

        if (pos < 0 || pos >= p->len)
                return;

        if (pos == 0) {
                l_pop_front(p);
                return;
        }

        prev = p->head;
        for (i = 0; i < pos - 1; i++)
                prev = prev->next;

        e = prev->next;
        prev->next = e->next;
        if (e == p->tail)
                p->tail = prev;
        free(e);
        p->len--;
}

/*
  p-ийн зааж буй List-н утгуудыг хэвлэнэ.
  Хамгийн эхний элементээс эхлэн дарааллаар, нэг мөрөнд
  нэг л элемент хэвлэнэ.
 */
void l_print(List *p)
{
        Elm *e;
        for (e = p->head; e != NULL; e = e->next)
                printf("%s %s %s\n", e->x.ovog, e->x.ner, e->x.id);
}

/*
  p-ийн зааж буй List-с id-тай оюутныг хайн олдсон хаягийг буцаана.
  Олдохгүй бол NULL хаяг буцаана.
 */
Elm *l_search(List *p, const char id[])
{
        Elm *e;
        for (e = p->head; e != NULL; e = e->next) {
                if (strcmp(e->x.id, id) == 0)
                        return e;
        }
        return NULL;
}
