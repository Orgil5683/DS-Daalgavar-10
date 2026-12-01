#include "DS.h"

static Elm *new_elm(Student	 x)
{
        Elm *e = (Elm *)malloc(sizeof(Elm));
        if (e != NULL) {
                e->x = x;
                e->next = NULL;
        }
        return e;
}

/* p-ийн зааж буй List-д x утгыг төгсгөлд хийнэ */
void l_push_back(List *p, Student x)
{
	Elm *e = new_elm(x);
    if (e == NULL)
        return;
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
	if (e == NULL)
        return;
	e->next = p->head;
	p->head = e;
	if(p->tail == NULL)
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
	if(pos >= p->len || pos < 0){
		l_push_back(p, x);
		return;
	}
	if(pos == 0){
		l_push_front(p, x);
		return;
	}

	Elm *prev = p->head;
	int i;
	for(i = 0; i < pos - 1; i++){
		prev = prev->next;
	}
	Elm *e = new_elm(x);
	if(e == NULL)
		return;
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
	if(p->head == NULL)
		return;
	Elm *old = p->head;
	p->head = old->next;
	if(p->head == NULL)
		p->tail = NULL;
	free(old);
	p->len--;
}

/* p-ийн зааж буй List-н төгсгөлөөс гаргана */
void l_pop_back(List *p)
{
	if(p->head == NULL)
		return;
	if(p->head == p->tail){
		free(p->head);
		p->head = NULL;
		p->tail = NULL;
		p->len--;
		return;
	}
	Elm *prev = p->head;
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
	if (pos < 0 || pos >= p->len)  
        return;
    if (pos == 0) {
        l_pop_front(p);
        return;                 
    }
    Elm *prev = p->head;
    for (int i = 0; i < pos - 1; i++)
        prev = prev->next;
    Elm *target = prev->next;
    prev->next = target->next;
    if (target == p->tail)         
        p->tail = prev;
    free(target);
    p->len--;
}

/*
  p-ийн зааж буй List-н утгуудыг хэвлэнэ.
  Хамгийн эхний элементээс эхлэн дарааллаар, нэг мөрөнд
  нэг л элемент хэвлэнэ.
 */
void l_print(List *p)
{
	Elm *cur = p->head;
	while(cur != NULL){
		printf("%d\n", cur->x);
		cur = cur->next;
	}
}

/*
  p-ийн зааж буй List-с id-тай оюутныг хайн олдсон хаягийг буцаана.
  Олдохгүй бол NULL хаяг буцаана.
 */
Elm *l_search(List *p, const char id[])
{
	Elm *cur = p->head;
	while(cur != NULL){
		if(cur->x == x)
			return cur;
		cur = cur->next;
	}
	return NULL;
}
