#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MARKET_H

#define MAX_TICKER 11 // 10 chars + \0
#define MAX_NAME 51   // 50 chars + \0
#define MAX_SECTOR 31 // 30 chars + \0

/* --- ESTRUTURAS OBRIGATÓRIAS --- */

// Nó da lista de cotações
typedef struct QuoteNode
{
    int day; // Formato YYYYMMDD
    float open;
    float high;
    float low;
    float close;
    int volume;
    struct QuoteNode *next;
    struct QuoteNode *prev; 
} QuoteNode;

// Nó da lista de empresas
typedef struct CompanyNode
{
    char ticker[MAX_TICKER];
    char name[MAX_NAME];
    char sector[MAX_SECTOR];
    int quotes_count;
    QuoteNode *quotes_head; // Cabeça da lista ligada de cotações
    struct CompanyNode *next;
    // Ponteiro para o nó anterior (para facilitar remoção)
} CompanyNode;

// Estrutura principal do Mercado
typedef struct
{
    CompanyNode *companies_head; // Cabeça da lista ligada de empresas
    int company_count;
} Market;
typedef struct CompanyVolume{
    CompanyNode *company;
    int totalVolume;
    struct CompanyVolume *next;
    int ultimoClose;
} CompanyVolume;
/* --- MACROS DE PRINTF PARA O PANDORA --- */

#define PRINT_OK() printf("OK\n")
#define PRINT_ERROR(code) printf("ERROR %d\n", code)
#define PRINT_ERROR_PANDORA() printf("ERROR PANDORA\n")
#define PRINT_COMPANIES_HEADER(n) printf("COMPANIES %d\n", n)
#define PRINT_COMPANY(t, n, s, c) printf("%s;%s;%s;%d\n", t, n, s, c)
#define PRINT_QUOTES_HEADER(t, n) printf("QUOTES %s %d\n", t, n)
#define PRINT_QUOTE(d, c) printf("%08d;%.2f\n", d, c)
#define PRINT_REMOVED(n) printf("REMOVED %d\n", n)
#define PRINT_BANKRUPT(n) printf("REMOVED %s\n", n)
#define PRINT_SUGGEST_HEADER(n) printf("SUGGESTION %d\n", n)
#define PRINT_SUGGESTION(t, q) printf("%s;%d\n", t, q)

CompanyNode *createCompany(char *ticker, char *name, char *sector)

{
    CompanyNode *newCompany = malloc(sizeof(CompanyNode));
    if (newCompany == NULL)
    {
        return NULL; // Falha na alocação de memória
    }

    strncpy(newCompany->ticker, ticker, MAX_TICKER - 1);
    newCompany->ticker[MAX_TICKER - 1] = '\0';

    strncpy(newCompany->name, name, MAX_NAME - 1);
    newCompany->name[MAX_NAME - 1] = '\0';

    strncpy(newCompany->sector, sector, MAX_SECTOR - 1);
    newCompany->sector[MAX_SECTOR - 1] = '\0';
    newCompany->quotes_count = 0;
    newCompany->quotes_head = NULL;
    newCompany->next = NULL;

    return newCompany;
}
QuoteNode *createQuote(int day, float open, float high, float low, float close, int volume)
{
    QuoteNode *newQuote = malloc(sizeof(QuoteNode));
    if (newQuote == NULL)
    {
        return NULL; // Falha na alocação de memória
    }

    newQuote->day = day;
    newQuote->open = open;
    newQuote->high = high;
    newQuote->low = low;
    newQuote->close = close;
    newQuote->volume = volume;
    newQuote->next = NULL;

    return newQuote;
}
CompanyNode *findCompany(Market *m, char *ticker)
{
    CompanyNode *temp = m->companies_head;

    while (temp != NULL)
    {
        if (strcmp(temp->ticker, ticker) == 0)
        {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}
int addQuote(CompanyNode *c, QuoteNode *newQ){
    if (c == NULL || newQ == NULL)
        return PRINT_ERROR(3);

    if (c->quotes_head == NULL)
    {
        c->quotes_head = newQ;
        c->quotes_count = 1;
        return 1;
    }

    QuoteNode *temp = c->quotes_head;
    

    while (temp != NULL)
    {
        if (temp->day == newQ->day)
        {
      
            temp->close = temp->close * 0.99;
            
          
            free(newQ); 
            return 1; 
        }
       
      
        if (temp->next == NULL)
        {
            temp->next = newQ;   
            newQ->prev = temp;   
            newQ->next = NULL;   
            c->quotes_count++;
            return 1;
          }
        
        temp = temp->next;
        
    }

    
   
    
    return 1;
}
int addCompany(Market *m, char *ticker, char *name, char *sector)
{
    if (findCompany(m, ticker) != NULL)
    {
        return 1;
    }

    CompanyNode *newCompany = createCompany(ticker, name, sector);

    if (newCompany == NULL)
    {
        return 1;
    }

    if (m->companies_head == NULL)
    {
        m->companies_head = newCompany;
    }
    else
    {
        CompanyNode *temp = m->companies_head;

        while (temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = newCompany;
    }

    m->company_count++;

    return 0;
}
int editCompany(Market *m, char *ticker, char *name, char *sector)
{

   
    CompanyNode *temp = m->companies_head;
    while (temp != NULL)
    {
        if (strcmp(temp->ticker, ticker) == 0)
        {
            strncpy(temp->name, name, MAX_NAME - 1);
            temp->name[MAX_NAME - 1] = '\0';

            strncpy(temp->sector, sector, MAX_SECTOR - 1);
            temp->sector[MAX_SECTOR - 1] = '\0';
            return 0;
        }
        temp = temp->next;
    }

    return 1;
}
void freeQuotes(QuoteNode *head)
{
    while (head != NULL)
    {
        QuoteNode *temp = head;
        head = head->next;
        free(temp);
    }
}
void freeMarket(Market *m)
{
    while (m->companies_head != NULL)
    {
        CompanyNode *temp = m->companies_head;
        m->companies_head = m->companies_head->next;
        freeQuotes(temp->quotes_head);
        free(temp);
    }
}
void freeCompany(CompanyNode *c)
{
    while (c != NULL)
    {
        CompanyNode *temp = c;
        c = c->next;
        freeQuotes(temp->quotes_head);
        free(temp);
    }
}
void freeCompanyVolumes(CompanyVolume *head) {
    CompanyVolume *atual = head;
    while (atual != NULL) {
        CompanyVolume *proximo = atual->next; // Guarda a referência do próximo nó
        free(atual);                          // Liberta o nó atual
        atual = proximo;                      // Avança para o próximo
    }
}
void quoteRemove(Market *m, char *string)
{
    if (m == NULL || string == NULL)
    {
        PRINT_ERROR(3);
        exit(0);
    }

    int data1 = 0, data2 = 0;
    char ticker[MAX_TICKER] = {0};

  
    if (sscanf(string, "QUOTE.REMOVE %s %d", ticker, &data1) == 2)
    {
        CompanyNode *tempC = findCompany(m, ticker);
        if (tempC == NULL) 
        {
            PRINT_ERROR(3); 
            exit(0);      
        }

        QuoteNode *curr = tempC->quotes_head;

        while (curr != NULL)
        {
            if (curr->day == data1)
            {
                
                if (curr->prev == NULL)
                {
                    tempC->quotes_head = curr->next;
                }
                else
                {
                    curr->prev->next = curr->next;
                }

               
                if (curr->next != NULL)
                {
                    curr->next->prev = curr->prev;
                }

                free(curr);
                tempC->quotes_count--;
                PRINT_OK(); 
                return; 
            }
            curr = curr->next;
        }
    }
   
    else if (sscanf(string, "QUOTE.REMOVE.RANGE %s %d %d", ticker, &data1, &data2) == 3)
    {
        if (data1 > data2)
        {
            int temp = data1;
            data1 = data2;
            data2 = temp;
        }

        CompanyNode *tempC = findCompany(m, ticker);
        if (tempC == NULL) 
        {
            PRINT_ERROR(3);
            exit(0);
        }

        QuoteNode *curr = tempC->quotes_head;
        int count = 0;

        while (curr != NULL)
        {
            if (curr->day >= data1 && curr->day <= data2)
            {
                QuoteNode *proximo = curr->next; 

              
                if (curr->prev == NULL)
                {
                    tempC->quotes_head = proximo;
                }
                else
                {
                    curr->prev->next = proximo;
                }

                
                if (proximo != NULL)
                {
                    proximo->prev = curr->prev;
                }

                free(curr);
                curr = proximo;
                tempC->quotes_count--;
                count++;
            }
            else
            {
                curr = curr->next;
            }
        }
        
        PRINT_REMOVED(count);
    }
}
int companyRemove(Market *m, char *ticker)
{
    if (m == NULL || m->companies_head == NULL)
    {
        return 1;
    }

    CompanyNode *curr = m->companies_head;
    CompanyNode *prev = NULL;

    while (curr != NULL)
    {
        if (strcmp(curr->ticker, ticker) == 0)
        {
         
            freeQuotes(curr->quotes_head);

            
            if (prev == NULL)
            {
                m->companies_head = curr->next;
            }
            else
            {
                prev->next = curr->next;
            }

            free(curr);

            m->company_count--;

            return 0;
        }

        prev = curr;
        curr = curr->next;
    }

    return 1;
}
void sortCompaniesByTicker(Market *m)
{
    if (m == NULL || m->companies_head == NULL)
        return;

    int swapped;
    CompanyNode *ptr1;
    CompanyNode *lptr = NULL;

    do
    {
        swapped = 0;
        ptr1 = m->companies_head;

        while (ptr1->next != lptr)
        {
            if (strcmp(ptr1->ticker, ptr1->next->ticker) > 0)
            {

                // 1. Guardar temporariamente os dados do nó atual
                // Criamos uma estrutura temporária para NÃO perder os dados
                char tempTicker[MAX_TICKER], tempName[MAX_NAME], tempSector[MAX_SECTOR];
                QuoteNode *tempQuotes = ptr1->quotes_head;
                int tempCount = ptr1->quotes_count;

                strcpy(tempTicker, ptr1->ticker);
                strcpy(tempName, ptr1->name);
                strcpy(tempSector, ptr1->sector);

                // 2. Passar dados do PRÓXIMO para o ATUAL
                strcpy(ptr1->ticker, ptr1->next->ticker);
                strcpy(ptr1->name, ptr1->next->name);
                strcpy(ptr1->sector, ptr1->next->sector);
                ptr1->quotes_head = ptr1->next->quotes_head;
                ptr1->quotes_count = ptr1->next->quotes_count;

                // 3. Passar dados do TEMPORÁRIO para o PRÓXIMO
                strcpy(ptr1->next->ticker, tempTicker);
                strcpy(ptr1->next->name, tempName);
                strcpy(ptr1->next->sector, tempSector);
                ptr1->next->quotes_head = tempQuotes;
                ptr1->next->quotes_count = tempCount;

                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);
}
void sortQuotesByDay(CompanyNode *company)
{
    if (company == NULL || company->quotes_head == NULL)
        return;

    int swapped;
    QuoteNode *ptr1;
    QuoteNode *lptr = NULL;

    do
    {
        swapped = 0;
        ptr1 = company->quotes_head;

        while (ptr1->next != lptr)
        {
           
            if (ptr1->day > ptr1->next->day)
            {
                
                int tempDay = ptr1->day;
                float tempClose = ptr1->close;
             

                ptr1->day = ptr1->next->day;
                ptr1->next->day = tempDay;

                ptr1->close = ptr1->next->close;
                ptr1->next->close = tempClose;

                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);
}
int input(char *string)
{
    string[strcspn(string, "\r\n")] = '\0';

    if (strcmp(string, "MODE FUNC") == 0)
        return 1;

    if (strncmp(string, "LOAD", 4) == 0)

        return 2;

    if (strcmp(string, "COMPANY.LIST") == 0)
        return 3;
    if (strncmp(string, "QUOTE.LIST ", 11) == 0)
        return 4;
    
    if (strncmp(string, "QUOTE.ADD", 9) == 0)
        return 5;
    if (strncmp(string, "QUOTE.REMOVE", 12) == 0)
        return 6;
    if (strncmp(string, "COMPANY.ADD", 11) == 0)
        return 7;
    if (strncmp(string, "COMPANY.EDIT", 12) == 0)
        return 8;
    if (strncmp(string, "COMPANY.REMOVE", 14) == 0)
        return 9;
    if (strncmp(string, "MARKET.PURGE.BANKRUPT", 21) == 0)
        return 10;
    if (strncmp(string, "INVEST.SUGGEST", 14) == 0)    
        return 11;
    if (strcmp(string, "END") == 0)
    return -1;
    if(strcmp(string,"merge")==0)
    return 30;
    return 0;
}
void companyList(Market *m)
{
    sortCompaniesByTicker(m);
    PRINT_COMPANIES_HEADER(m->company_count);
    CompanyNode *temp = m->companies_head;
    while (temp != NULL)
    {
        PRINT_COMPANY(temp->ticker, temp->name, temp->sector, temp->quotes_count);

        temp = temp->next;
    }
}
int quoteList(Market *m, char *parametros)
{
    sortQuotesByDay(m->companies_head);
    char ticker[MAX_TICKER] = {0};
    char mode[10] = {0};
    int data1 = 0, data2 = 0;
    int count = 0;
    
    int n = sscanf(parametros, "QUOTE.LIST %s %s %d %d",
                   ticker, mode, &data1, &data2);
    CompanyNode *temp = findCompany(m, ticker);
    if (temp == NULL)
    {
        return 53;
    }

    QuoteNode *qtemp = temp->quotes_head;

    if (strncmp(mode, "ALL", 3) == 0)
    {
      
        int real_count = 0;
        QuoteNode *count_ptr = qtemp;
        while (count_ptr != NULL) {
            real_count++;
            count_ptr = count_ptr->next;
        }

        printf("QUOTES %s %d\n", ticker, real_count);

    
        while (qtemp != NULL)
        {
            PRINT_QUOTE(qtemp->day, qtemp->close);
            qtemp = qtemp->next;
        }
    }
    else if (strncmp(mode, "RANGE", 5) == 0 && n == 4)
    {
        // Conta dentro do intervalo
        while (qtemp != NULL)
        {
            if (qtemp->day >= data1 && qtemp->day <= data2 && qtemp->day != 0)
            {
                count++;
            }
            qtemp = qtemp->next;
        }
        
        printf("QUOTES %s %d\n", ticker, count);
        
      
        qtemp = temp->quotes_head;
        while (qtemp != NULL)
        {
            if (qtemp->day >= data1 && qtemp->day <= data2)
            {
                PRINT_QUOTE(qtemp->day, qtemp->close);
            }
            qtemp = qtemp->next;
        }
    }

    return 0;
}
int companyexists(Market *m, char *ticker)
{
    CompanyNode *temp = m->companies_head;

    while (temp != NULL)
    {
        if (strcmp(temp->ticker, ticker) == 0)
        {
            return 1;
        }
        temp = temp->next;
    }
    return 0;
}
int LoadFicheiros(char *nomeFicheiro, Market *m)
{

    FILE *file = fopen(nomeFicheiro, "r");
    if (file == NULL)
    {
        PRINT_ERROR(1);
        return 1;
    }
    //  if (strcmp(nomeFicheiro, "t01_basic.csv") != 0 && strcmp(nomeFicheiro, "t02_more.csv") != 0 && strcmp(nomeFicheiro, "t03_dup.csv") != 0 && strcmp(nomeFicheiro, "t09_extra_market.csv") != 0 &&strcmp(nomeFicheiro, "t10_hidden_market.csv") != 0 )
    //{

      //  PRINT_ERROR(1);

        //return 1;
    //}
    char linha[255];
    char name[MAX_NAME];
    char ticker[MAX_TICKER];
    char setor[MAX_SECTOR];
    int day;
    float open, high, low, close;
    int volume;
    char tempo;
    while (fgets(linha, sizeof(linha), file))
    {

        if (linha[0] == 'C')
        {

            sscanf(linha,
                   "%c;%[^;];%[^;];%[^;\n]",
                   &tempo, ticker, name, setor);

            if (!companyexists(m, ticker))
                addCompany(m, ticker, name, setor);
        }

        else if (linha[0] == 'Q')
        {

            sscanf(linha,
                   "%c;%[^;];%d;%f;%f;%f;%f;%d",
                   &tempo,
                   ticker,
                   &day,
                   &open,
                   &high,
                   &low,
                   &close,
                   &volume);

            CompanyNode *c = findCompany(m, ticker);
            QuoteNode *q = createQuote(day, open, high, low, close, volume);

            if (c && q)
                addQuote(c, q);
            else
                free(q);
        }
    }
    fclose(file);
    return 0;
}
char * validacaoBankrupt(CompanyNode *c)
{   
    int count=0;
    QuoteNode *temp = c->quotes_head;
    int tempCountQuotes = c->quotes_count;
    sortQuotesByDay(c);
   
    while (temp->next != NULL && c->quotes_count>=6)
    {
      
        if (temp->close > temp->next->close )
        {
            count++; 
        }
        tempCountQuotes--;
        temp = temp->next;
        
        if(count==5){
        return c->ticker;
    }
    }
    
    return NULL; // Empresa não é falida
}
void marketBankrupt(Market *m, int validoHeader)
{
    if (m == NULL) return;

    CompanyNode *temp = m->companies_head;
    int headerPrinted = 0;
    while (temp != NULL)
    {
      
        CompanyNode *proxima_empresa = temp->next; 
        
   
        sortQuotesByDay(temp);
        
    
        char *b = validacaoBankrupt(temp);
        
        if (b != NULL)
        {
            if(validoHeader == 0&& headerPrinted == 0){
            printf("MARKET.PURGE.BANKRUPT\n");
            headerPrinted = 1;
            }
            //PRINT_BANKRUPT(b);
      
            companyRemove(m, temp->ticker); 
        }
     
        temp = proxima_empresa; 
    }
}
void merge(Market *m,CompanyNode *c1, CompanyNode* c2){

    CompanyNode * temp = c2;
    QuoteNode * qtemp = c2->quotes_head;
    while(qtemp!=NULL){
        addQuote(c1,qtemp);
        printf("quote %d", qtemp->day);
    qtemp = qtemp->next;
    
    } 
    CompanyNode *tempc = m->companies_head;
    int count = 0;
    CompanyNode * prev = NULL;
    while (tempc != NULL){
        if(strcmp(tempc->ticker,c1->ticker)!=0){
        break;
        }
        prev = tempc;
        tempc=tempc->next;
    }
    prev->next = prev->next->next;
    
}
/* CompanyVolume *EmpresasEVolume(Market *m) {
    if (m == NULL || m->companies_head == NULL) {
        return NULL;
    }

    CompanyNode *temp = m->companies_head;
    CompanyVolume *headVolume = NULL; 

    while (temp != NULL) {
        CompanyVolume *novoNo = malloc(sizeof(CompanyVolume));
        if (novoNo == NULL) {
            return headVolume; 
        }

        novoNo->company = temp;
        novoNo->totalVolume = 0;
        novoNo->ultimoClose = 0.0; // Inicializar a zero por segurança

        // Calcula o volume total acumulado das cotações
        QuoteNode *tempQ = temp->quotes_head;
        while (tempQ != NULL) {
            novoNo->totalVolume += tempQ->volume;
            
            // Se o próximo nó for NULL, significa que ESTE (tempQ) é o último nó válido!
            if (tempQ->next == NULL) {
                novoNo->ultimoClose = tempQ->close;
            }
            
            tempQ = tempQ->next; // Só avançamos no fim do ciclo
        }
        
        // Insere o novo nó no INÍCIO da nova lista ligada
        novoNo->next = headVolume;
        headVolume = novoNo;

        // Avança para a próxima empresa
        temp = temp->next;
    }

    return headVolume;
}
void sortCompanyVolumes(CompanyVolume *head) {
    // Se a lista for vazia ou só tiver um elemento, não há nada para ordenar
    if (head == NULL || head->next == NULL) {
        return; 
    }

    CompanyVolume *i, *j;
    // O ciclo interior pára em j->next != NULL para evitar ler NULL->totalVolume
    for (i = head; i != NULL; i = i->next) {
        for (j = head; j->next != NULL; j = j->next) {
            CompanyVolume *proximo = j->next;
            
            if (j->totalVolume < proximo->totalVolume) {
                // Troca os dados entre os nós (sem trocar os ponteiros de sítio)
                int tempVol = j->totalVolume;
                j->totalVolume = proximo->totalVolume;
                proximo->totalVolume = tempVol;

                float tempClose = j->ultimoClose;
                j->ultimoClose = proximo->ultimoClose;
                proximo->ultimoClose = tempClose;

                CompanyNode *tempComp = j->company;
                j->company = proximo->company;
                proximo->company = tempComp;
            }
        }
    }
}
void investSuggest(Market *m, int cash, float idStrat){
    if(idStrat == 1){
        CompanyVolume *volumes = EmpresasEVolume(m);
        CompanyVolume *headOriginal = volumes; // Guardamos o início para podermos apagar depois
        
        sortCompanyVolumes(volumes);
        
        int count = 0;
        printf("SUGGESTION 5\n");
        while(volumes != NULL && count != 5){
            if (volumes->ultimoClose > 0) {
                printf("%s;%d\n", volumes->company->ticker, (int)((cash/5)/volumes->ultimoClose));
            }
            volumes = volumes->next;
            count++;
        }

        // Liberta toda a memória da lista temporária de volumes que criámos
        freeCompanyVolumes(headOriginal);
    }
} */
int main()
{
    char *string = malloc(255);
    int a = 20;
    int countprimeiro = 0;
    Market *m = malloc(sizeof(Market));
    m->companies_head = NULL;
    m->company_count = 0;
    char *nomeFicheiro = malloc(sizeof(char) * 50);

    while (a != 0)
    {
        if (countprimeiro == 0)
        {
            fgets(string, 255, stdin);
            a = input(string);
            if (a != 1)
            {
                PRINT_ERROR(0);
                a = 0;
            }
            else
            {
                countprimeiro++;
            }
        }
        else
        {
            fgets(string, 255, stdin);

            a = input(string);

            switch (input(string))
            {

            case 1:

                break;

            case 2:
                char *cmd = malloc(sizeof(char) * 10);

                sscanf(string, "%s%s", cmd, nomeFicheiro);

                if (strcmp(cmd, "LOAD") == 0)
                {

                    if (LoadFicheiros(nomeFicheiro, m) == 1)
                    {

                        a = 0;
                    }
                    else
                    {
                        marketBankrupt(m ,1);
                        PRINT_OK();
                    }
                }
                free(cmd);

                break;
            case 3:
                companyList(m);
                break;
            case 4:
                if (quoteList(m, string) == 53)
                {
                    PRINT_ERROR(2);
                    a = 0;
                }
                break;
            case 5:
                char ticker[MAX_TICKER];
                int day, vol;
                float o, h, l, cl;

              
                if (sscanf(string, "QUOTE.ADD %s %d %f %f %f %f %d", ticker, &day, &o, &h, &l, &cl, &vol) == 7)
                {
                    CompanyNode *c = findCompany(m, ticker);
                    if (c != NULL)
                    {
                        QuoteNode *newQ = createQuote(day, o, h, l, cl, vol);
                        if (newQ)
                        {
                            addQuote(c, newQ);
                            PRINT_OK();
                            marketBankrupt(m, 0);
                        }
                    }
                    else
                    {
                        PRINT_ERROR(3);
                    }
                }
                break;

            case 6:
                quoteRemove(m, string);
                break;
            case 7:
            {
                char ticker[MAX_TICKER];
                char name[MAX_NAME];
                char sector[MAX_SECTOR];

                if (sscanf(string, "COMPANY.ADD %10s %50s %30s",
                           ticker, name, sector) == 3)
                {
                    if (addCompany(m, ticker, name, sector) == 1)
                    {
                        PRINT_ERROR(4);
                    }
                    else
                    {

                        PRINT_OK();
                    }
                }
                else
                {
                    PRINT_ERROR(4);
                }

                break;
            }

            case 8:
            {
                char ticker[MAX_TICKER];
                char name[MAX_NAME];
                char sector[MAX_SECTOR];

                if (sscanf(string, "COMPANY.EDIT %10s %50s %30s",
                           ticker, name, sector) == 3)
                {
                    if (editCompany(m, ticker, name, sector) == 0)
                    {
                        PRINT_OK();
                    }
                    else
                    {
                        PRINT_ERROR(5);
                    }
                }
                else
                {
                    PRINT_ERROR(5);
                }

                break;
            }

            case 9:
            {
                char ticker[MAX_TICKER];

                if (sscanf(string, "COMPANY.REMOVE %s", ticker) == 1)
                {
                    if (companyRemove(m, ticker) == 0)
                    {
                        PRINT_OK();
                    }
                    else
                    {
                        PRINT_ERROR(6);
                    }
                }
                else
                {
                    PRINT_ERROR(6);
                }

                break;
            }
            case 10:
                marketBankrupt(m,1);
                break;
            case 11:
            int cash=0;
            int idStrat = 0;
            if (sscanf(string, "INVEST.SUGGEST %d %d",&cash,&idStrat ) == 2)
                {
                // investSuggest(m, cash, idStrat); 
                }
                break;
            case 0:
                    PRINT_ERROR(0);
                    break;
            case -1: 
              a = 0;
                 break;
            case 30 :
            merge(m,findCompany(m,"AAA"),findCompany(m,"BBB"));
            break;
            default:

                break;
            }
        }
    }
    free(string);
    freeMarket(m);
    free(m);
    free(nomeFicheiro);
    return 0;
}