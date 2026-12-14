#ifndef RELOGIO_H
#define RELOGIO_H

/** @file relogio.h
 *  @brief Ajuda na data e hora local: devolve a data de hoje, a de ontem
 *         e a hora atual, em formatos numéricos simples. */

/**
 * @brief Informa a data de hoje, no fuso do computador
 * @return data no formato AAAAMMDD (ex.: 20261129 para 29/11/2026)
 */
int relogio_hoje(void);

/**
 * @brief Informa a data de ontem, no fuso do computador
 * @return data no formato AAAAMMDD (ex.: 20261128 quando hoje é 29/11/2026);
 *         vale também na virada de mês e de ano
 */
int relogio_ontem(void);

/**
 * @brief Informa o horário atual, no fuso que o computador usa
 * @return hora cheia de 0 a 23 (ex.: 14 para qualquer horário entre 14:00
 *         e 14:59)
 */
int relogio_hora(void);

#endif /* RELOGIO_H */