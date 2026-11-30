
#include <time.h>
#include "relogio.h"

// Transforma a data no formato AAAAMMDD
static int formatar(const struct tm *tm) {
    return (tm->tm_year + 1900) * 10000
         + (tm->tm_mon + 1) * 100
         + tm->tm_mday;
}

// Retorna a data de hoje
int relogio_hoje(void) {
    time_t agora = time(NULL);

    if (agora == (time_t)-1)
        return -1;

    struct tm *data = localtime(&agora);

    if (data == NULL)
        return -1;

    return formatar(data);
}

// Retorna a data de ontem
int relogio_ontem(void) {
    time_t agora = time(NULL);

    if (agora == (time_t)-1)
        return -1;

    struct tm *data = localtime(&agora);

    if (data == NULL)
        return -1;

    struct tm ontem = *data;

    ontem.tm_mday--;
    ontem.tm_hour = 12;
    ontem.tm_min = 0;
    ontem.tm_sec = 0;
    ontem.tm_isdst = -1;

    if (mktime(&ontem) == (time_t)-1)
        return -1;

    return formatar(&ontem);
}

// Retorna a hora atual
int relogio_hora(void) {
    time_t agora = time(NULL);

    if (agora == (time_t)-1)
        return -1;

    struct tm *data = localtime(&agora);

    if (data == NULL)
        return -1;

    return data->tm_hour;
}
