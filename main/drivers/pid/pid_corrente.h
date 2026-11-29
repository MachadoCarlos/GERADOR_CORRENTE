/**
 * @file pid_corrente.h
 * @brief Modulo puro e portavel de controle PID discreto para malha fechada de corrente.
 *
 * Como este modulo funciona:
 * Este controlador e 100% independente de hardware (sans-I/O e sem RTOS).
 * Ele recebe o valor desejado (setpoint) e o valor medido pelo sensor (INA226)
 * e calcula o novo codigo digital de saida para o conversor D/A (MCP4725).
 *
 * Recursos implementados para estabilidade em microamperes:
 * - Feedforward (pre-alimentacao): estima o codigo inicial do DAC com base no
 *   ganho estatico da planta, acelerando a resposta em degraus de corrente.
 * - Anti-Windup por saturacao: impede o acumulo excessivo do termo integral
 *   quando a saida atinge o limite minimo (0) ou maximo (4095) do DAC.
 * - Derivativo filtrado (D-filter): aplica um filtro passa-baixa de primeira
 *   ordem na derivada do erro (ou da medicao) para nao amplificar ruido do ADC.
 * - Banda morta (Deadband): congela micro-oscilacoes de +/- 1 bit quando o
 *   erro ja esta dentro da tolerancia exigida pela calibracao.
 */

#pragma once

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================================
 * Estruturas de Configuracao e Estado do Controlador PID
 * ============================================================================ */

/**
 * @brief Parametros de sintonia e limites fisicos do controlador PID.
 */
typedef struct {
    float kp;                   /**< Ganho Proporcional (bits DAC / unidade de erro) */
    float ki;                   /**< Ganho Integral (bits DAC / (unidade * segundo)) */
    float kd;                   /**< Ganho Derivativo (bits DAC * segundo / unidade) */
    float tauFiltroDerivativo;  /**< Constante de tempo do filtro passa-baixa no D (segundos). Ex: 0.05f */
    float periodoAmostragemSeg; /**< Intervalo fixo entre execucoes do PID em segundos. Ex: 0.025f */
    float ganhoFeedforward;     /**< Relacao teorica bits DAC / unidade (ex: 4095.0f / 2500.0f uA) */
    float bandaMorta;           /**< Tolerancia de erro absoluto onde a saida congela (ex: 0.25f uA) */
    float saidaMinima;          /**< Limite inferior da saida (ex: 0.0f para DAC) */
    float saidaMaxima;          /**< Limite superior da saida (ex: 4095.0f para DAC 12 bits) */
} pid_corrente_config_t;

/**
 * @brief Instancia de estado do controlador PID (alocada estaticamente).
 *
 * Guarda a memoria interna entre ciclos de amostragem (integrador, erro
 * anterior e filtro derivativo). Cada canal ou malha deve possuir sua propria
 * instancia para garantir reentrancia e seguranca entre tarefas.
 */
typedef struct {
    pid_corrente_config_t cfg;  /**< Copia dos parametros de sintonia ativos */
    float setpoint;             /**< Valor alvo atual (ex: corrente em uA) */
    float termoIntegral;        /**< Acumulador interno da acao integral */
    float termoDerivativo;      /**< Valor filtrado atual da acao derivativa */
    float erroAnterior;         /**< Erro registrado no ciclo de amostragem anterior */
    float medicaoAnterior;      /**< Ultima leitura valida do sensor (derivada na medicao) */
    float saidaAtualFloat;      /**< Saida continua calculada antes do arredondamento */
    uint16_t saidaAtualDac;     /**< Saida inteira saturada pronta para o DAC (0 a 4095) */
    bool habilitado;            /**< Indica se a malha esta ativa (true) ou zerada (false) */
    bool primeiroCiclo;         /**< Flag interna para evitar salto derivativo na partida */
} pid_corrente_instancia_t;

/* ============================================================================
 * Funcoes Publicas do Controlador PID
 * ============================================================================ */

/**
 * @brief Inicializa a instancia do controlador PID e zera seus acumuladores.
 *
 * @param[out] inst Ponteiro para a instancia do controlador PID.
 * @param[in]  cfg  Ponteiro para a estrutura com ganhos e limites configurados.
 * @return true se os parametros forem validos (periodo > 0 e max > min), false caso contrario.
 */
bool PID_Inicializar(pid_corrente_instancia_t *inst, const pid_corrente_config_t *cfg);

/**
 * @brief Atualiza os ganhos (Kp, Ki, Kd) em tempo de execucao sem zerar o estado.
 *
 * Util para sintonia fina na bancada sem causar degrau brusco na corrente de saida.
 *
 * @param[in,out] inst Ponteiro para a instancia do controlador PID.
 * @param[in]     kp   Novo ganho proporcional.
 * @param[in]     ki   Novo ganho integral.
 * @param[in]     kd   Novo ganho derivativo.
 */
void PID_AtualizarGanhos(pid_corrente_instancia_t *inst, float kp, float ki, float kd);

/**
 * @brief Zera os acumuladores internos e coloca a saida do DAC em 0.
 *
 * @param[in,out] inst Ponteiro para a instancia do controlador PID.
 */
void PID_Resetar(pid_corrente_instancia_t *inst);

/**
 * @brief Define um novo valor alvo (setpoint) para a malha de controle.
 *
 * Se o setpoint for menor ou igual a zero, desabilita a malha e zera a saida.
 * Caso contrario, aplica o feedforward no integrador para aproximar a saida
 * imediatamente do valor esperado antes da correcao fina.
 *
 * @param[in,out] inst         Ponteiro para a instancia do controlador PID.
 * @param[in]     novoSetpoint Novo valor alvo na mesma unidade da medicao (ex: uA).
 */
void PID_DefinirSetpoint(pid_corrente_instancia_t *inst, float novoSetpoint);

/**
 * @brief Executa um passo de calculo do algoritmo PID discreto.
 *
 * Deve ser chamada periodicamente respeitando o intervalo definido em
 * periodoAmostragemSeg (ex: dentro de uma task FreeRTOS com vTaskDelayUntil).
 *
 * @param[in,out] inst        Ponteiro para a instancia do controlador PID.
 * @param[in]     valorMedido Leitura atual fornecida pelo sensor (ex: corrente em uA do INA226).
 * @return Codigo inteiro de 16 bits saturado (ex: 0 a 4095) pronto para enviar ao DAC.
 */
uint16_t PID_Calcular(pid_corrente_instancia_t *inst, float valorMedido);

#ifdef __cplusplus
}
#endif