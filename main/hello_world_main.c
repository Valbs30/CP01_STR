/*
 * SPDX-FileCopyrightText: 2010-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */
 
#include <stdio.h>
#include <inttypes.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_system.h"
 
// Declaração dos semáforos
SemaphoreHandle_t semTask1;
SemaphoreHandle_t semTask2;
SemaphoreHandle_t semTask3;
 
// Nome
const char* nome = "Lucas Valbusa";
 
// Task 1
void Task1(void *pvParameters) {
    while (1) {
        // Espera ser liberada pelo semáforo
        xSemaphoreTake(semTask1, portMAX_DELAY);
        printf("[Tarefa 1] Executou - %s\n", nome);
        vTaskDelay(pdMS_TO_TICKS(1000)); // Delay de 1 segundo
        xSemaphoreGive(semTask2); // Libera próxima task
    }
}
 
// Task 2
void Task2(void *pvParameters) {
    while (1) {
        xSemaphoreTake(semTask2, portMAX_DELAY);
        printf("[Tarefa 2] Executou - %s\n", nome);
        vTaskDelay(pdMS_TO_TICKS(1000));
        xSemaphoreGive(semTask3);
    }
}
 
// Task 3
void Task3(void *pvParameters) {
    while (1) {
        xSemaphoreTake(semTask3, portMAX_DELAY);
        printf("[Tarefa 3] Executou - %s\n", nome);
        vTaskDelay(pdMS_TO_TICKS(1000));
        xSemaphoreGive(semTask1); // Reinicia ciclo
    }
}
 
void app_main(void) {
    // Criação dos semáforos binários
    semTask1 = xSemaphoreCreateBinary();
    semTask2 = xSemaphoreCreateBinary();
    semTask3 = xSemaphoreCreateBinary();
 
    if (semTask1 == NULL || semTask2 == NULL || semTask3 == NULL) {
        printf("Falha ao criar semáforos\n");
        return;
    }
 
    // Inicializa liberando a Task1
    xSemaphoreGive(semTask1);
 
    // Criação das tarefas
    xTaskCreate(Task1, "Task1", 2048, NULL, 5, NULL);
    xTaskCreate(Task2, "Task2", 2048, NULL, 5, NULL);
    xTaskCreate(Task3, "Task3", 2048, NULL, 5, NULL);
}