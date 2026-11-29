/**
 * @file pid_corrente.c
 * @brief Implementacao do controlador PID discreto com anti-windup e filtro derivativo.
 */

#include <math.h>
#include "pid_corrente.h"

/* ============================================================================
 * Funcoes Auxiliares Internas
 * ============================================================================ */

/**
 * @brief Limita um valor em ponto flutuante dentro da faixa [minimo, maximo].
 */
static float PID_Saturar(float valor, float minimo, float maximo)
{
    if (valor > maximo) {
        return maximo;
    }
    if (valor < minimo) {
        return minimo;
    }
    return valor;
}

/* ============================================================================
 * Implementacao da API Publica
 * ============================================================================ */

bool PID_Inicializar(pid_corrente_instancia_t *inst, const pid_corrente_config_t *cfg)
{
    if (!inst || !cfg) {
        return false;
    }

    if (cfg->periodoAmostragemSeg <= 0.0f || cfg->saidaMaxima <= cfg->saidaMinima) {
        return false;
    }

    inst->cfg = *cfg;
    PID_Resetar(inst);
    return true;
}

void PID_AtualizarGanhos(pid_corrente_instancia_t *inst, float kp, float ki, float kd)
{
    if (!inst) {
        return;
    }

    inst->cfg.kp = kp;
    inst->cfg.ki = ki;
    inst->cfg.kd = kd;
}

void PID_Resetar(pid_corrente_instancia_t *inst)
{
    if (!inst) {
        return;
    }

    inst->setpoint        = 0.0f;
    inst->termoIntegral   = 0.0f;
    inst->termoDerivativo = 0.0f;
    inst->erroAnterior    = 0.0f;
    inst->medicaoAnterior = 0.0f;
    inst->saidaAtualFloat = inst->cfg.saidaMinima;
    inst->saidaAtualDac   = (uint16_t)roundf(inst->cfg.saidaMinima);
    inst->habilitado      = false;
    inst->primeiroCiclo   = true;
}

void PID_DefinirSetpoint(pid_corrente_instancia_t *inst, float novoSetpoint)
{
    if (!inst) {
        return;
    }

    if (novoSetpoint <= 0.0f) {
        PID_Resetar(inst);
        return;
    }

    /* Se estava desligado, pre-carrega o integrador com o feedforward da planta */
    if (!inst->habilitado) {
        float estimativaInicial = novoSetpoint * inst->cfg.ganhoFeedforward;
        inst->termoIntegral = PID_Saturar(estimativaInicial, inst->cfg.saidaMinima, inst->cfg.saidaMaxima);
        inst->primeiroCiclo = true;
    } else {
        /* Em mudanca de degrau com a malha ja ativa, soma apenas a diferenca do feedforward */
        float deltaSetpoint = novoSetpoint - inst->setpoint;
        inst->termoIntegral += (deltaSetpoint * inst->cfg.ganhoFeedforward);
        inst->termoIntegral = PID_Saturar(inst->termoIntegral, inst->cfg.saidaMinima, inst->cfg.saidaMaxima);
    }

    inst->setpoint   = novoSetpoint;
    inst->habilitado = true;
}

uint16_t PID_Calcular(pid_corrente_instancia_t *inst, float valorMedido)
{
    if (!inst || !inst->habilitado) {
        return 0U;
    }

    float dt = inst->cfg.periodoAmostragemSeg;
    float erro = inst->setpoint - valorMedido;

    /* Na primeira execucao apos habilitar, sincroniza historico para evitar pico derivativo */
    if (inst->primeiroCiclo) {
        inst->erroAnterior    = erro;
        inst->medicaoAnterior = valorMedido;
        inst->primeiroCiclo   = false;
    }

    /* 1. Banda morta: se o erro ja esta dentro da tolerancia, mantem a saida atual */
    if (fabsf(erro) <= inst->cfg.bandaMorta) {
        inst->erroAnterior    = erro;
        inst->medicaoAnterior = valorMedido;
        return inst->saidaAtualDac;
    }

    /* 2. Termo Proporcional (P) */
    float termoP = inst->cfg.kp * erro;

    /* 3. Termo Derivativo (D) calculado sobre a medicao (Derivative-on-Measurement)
     * Evita o "tranco derivativo" (derivative kick) quando o usuario muda o setpoint.
     * Inclui filtro passa-baixa de primeira ordem para atenuar ruido do ADC. */
    float termoD = 0.0f;
    if (inst->cfg.kd > 0.0f) {
        float derivadaMedicao = -(valorMedido - inst->medicaoAnterior) / dt;
        float tau = inst->cfg.tauFiltroDerivativo;

        if (tau > 0.0f) {
            float alpha = dt / (tau + dt);
            inst->termoDerivativo = inst->termoDerivativo + alpha * (derivadaMedicao - inst->termoDerivativo);
        } else {
            inst->termoDerivativo = derivadaMedicao;
        }
        termoD = inst->cfg.kd * inst->termoDerivativo;
    }

    /* 4. Termo Integral (I) com Anti-Windup por integracao condicional (clamping) */
    float candidataIntegral = inst->termoIntegral + (inst->cfg.ki * erro * dt);
    float saidaSemSaturar   = termoP + candidataIntegral + termoD;

    /* So aceita o incremento do integrador se a saida nao estiver saturada
     * ou se o erro estiver ajudando a tirar a saida da saturacao */
    bool saturandoAcima  = (saidaSemSaturar > inst->cfg.saidaMaxima) && (erro > 0.0f);
    bool saturandoAbaixo = (saidaSemSaturar < inst->cfg.saidaMinima) && (erro < 0.0f);

    if (!saturandoAcima && !saturandoAbaixo) {
        inst->termoIntegral = PID_Saturar(candidataIntegral, inst->cfg.saidaMinima, inst->cfg.saidaMaxima);
    }

    /* 5. Soma final P + I + D, satura nos limites do DAC e arredonda */
    inst->saidaAtualFloat = PID_Saturar(termoP + inst->termoIntegral + termoD,
                                        inst->cfg.saidaMinima,
                                        inst->cfg.saidaMaxima);

    inst->saidaAtualDac   = (uint16_t)roundf(inst->saidaAtualFloat);
    inst->erroAnterior    = erro;
    inst->medicaoAnterior = valorMedido;

    return inst->saidaAtualDac;
}