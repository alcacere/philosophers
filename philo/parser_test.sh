#!/bin/bash

# ==============================================================================
# CONFIGURACIÓN
# ==============================================================================
PHILO="./bin/philo" # Ajusta si tu ejecutable está en otro sitio
VALGRIND_CHECK=1    # 1 para activar Valgrind, 0 para desactivar (más rápido)

# Colores
RED="\033[1;31m"
GREEN="\033[1;32m"
YELLOW="\033[1;33m"
CYAN="\033[1;36m"
RESET="\033[0m"

# Contadores
TOTAL=0
PASSED=0
FAILED=0
LEAKS=0

# ==============================================================================
# FUNCIONES AUXILIARES
# ==============================================================================

print_header() {
    echo -e "${CYAN}======================================================${RESET}"
    echo -e "${CYAN}   🧪 PHILO PARSER STRESS TESTER (Anti-Crash) 🧪    ${RESET}"
    echo -e "${CYAN}======================================================${RESET}"
    if [ ! -f "$PHILO" ]; then
        echo -e "${RED}Error: No se encuentra el ejecutable $PHILO${RESET}"
        exit 1
    fi
}

# Ejecuta un test que SE ESPERA QUE FALLE (retorno != 0)
# Uso: run_fail_test "Descripción" "Argumentos"
run_fail_test() {
    local desc="$1"
    local args="$2"
    ((TOTAL++))

    printf "%-50s" "$desc"

    # 1. Ejecución normal para comprobar Exit Code
    $PHILO $args > /dev/null 2>&1
    local exit_code=$?

    if [ $exit_code -ne 0 ]; then
        printf "[${GREEN}OK - Rechazado${RESET}] "
    else
        printf "[${RED}KO - Aceptado${RESET}] "
        ((FAILED++))
        echo -e "\n   ${RED}❌ Fallo: El programa aceptó argumentos inválidos: '$args'${RESET}"
        return
    fi

    # 2. Ejecución con Valgrind (si está activado) para comprobar Leaks/Double Free
    if [ $VALGRIND_CHECK -eq 1 ] && command -v valgrind &> /dev/null; then
        valgrind --leak-check=full --error-exitcode=42 --quiet $PHILO $args > /dev/null 2>&1
        local vg_code=$?
        
        # El programa debe salir con error (porque los args son malos), pero NO con error 42 (leaks)
        # Y sobre todo, NO debe crashear por double free (exit code > 128)
        
        if [ $vg_code -eq 42 ]; then
            printf "${RED}[LEAKS]${RESET}\n"
            echo -e "   ${RED}💧 Valgrind detectó fugas de memoria al manejar el error.${RESET}"
            ((LEAKS++))
            ((FAILED++))
        elif [ $vg_code -ge 128 ]; then
            printf "${RED}[CRASH]${RESET}\n"
            echo -e "   ${RED}💥 CRASH: Double Free o Segfault detectado con '$args'.${RESET}"
            ((FAILED++))
        else
            printf "${GREEN}[MEM OK]${RESET}\n"
            ((PASSED++))
        fi
    else
        echo ""
        ((PASSED++))
    fi
}

# ==============================================================================
# INICIO DE TESTS
# ==============================================================================

print_header

echo -e "\n${YELLOW}--- 1. Pruebas de Cantidad de Argumentos ---${RESET}"
run_fail_test "Sin argumentos" ""
run_fail_test "1 argumento" "5"
run_fail_test "2 argumentos" "5 800"
run_fail_test "3 argumentos" "5 800 200"
run_fail_test "6 argumentos (sobran)" "5 800 200 200 7 8"

echo -e "\n${YELLOW}--- 2. Pruebas de Caracteres No Numéricos ---${RESET}"
run_fail_test "Filósofos con letra" "a 800 200 200"
run_fail_test "Tiempo morir con letra" "5 800a 200 200"
run_fail_test "Tiempo comer con letra" "5 800 200b 200"
run_fail_test "Tiempo dormir con letra" "5 800 200 200c"
run_fail_test "Comidas con letra" "5 800 200 200 7d"
run_fail_test "Argumento vacío en medio" "5 '' 200 200"
run_fail_test "Símbolos especiales" "5 800 @ 200"

echo -e "\n${YELLOW}--- 3. Pruebas de Números Negativos ---${RESET}"
run_fail_test "Filósofos negativos" "-5 800 200 200"
run_fail_test "Tiempo morir negativo" "5 -800 200 200"
run_fail_test "Tiempo comer negativo" "5 800 -200 200"
run_fail_test "Tiempo dormir negativo" "5 800 200 -200"
run_fail_test "Comidas negativas" "5 800 200 200 -5"

echo -e "\n${YELLOW}--- 4. Pruebas de Ceros (Valores Prohibidos) ---${RESET}"
run_fail_test "0 Filósofos" "0 800 200 200"
run_fail_test "Tiempo morir 0" "5 0 200 200"
run_fail_test "Tiempo comer 0" "5 800 0 200"
run_fail_test "Tiempo dormir 0" "5 800 200 0"
# Nota: 0 comidas suele ser válido (termina instantáneamente), por eso no lo testeamos como fail aquí.

echo -e "\n${YELLOW}--- 5. Pruebas de Integer Overflow (INT_MAX) ---${RESET}"
# Asumiendo que usas int estándar. Si usas long, estos podrían pasar, ajusta según tu ft_atol
run_fail_test "Overflow Philos" "2147483648 800 200 200"
run_fail_test "Overflow Time" "5 999999999999 200 200"
run_fail_test "Overflow Comidas" "5 800 200 200 3000000000"

echo -e "\n${YELLOW}--- 6. Pruebas de Formato Extraño ---${RESET}"
run_fail_test "Doble signo" "++5 800 200 200"
run_fail_test "Signo incorrecto" "--5 800 200 200"
run_fail_test "Signo en medio" "5 800 2-00 200"
run_fail_test "Espacios en argumento (como string)" "5 \" 800\" 200 200"

# ==============================================================================
# RESUMEN
# ==============================================================================
echo -e "\n${CYAN}======================================================${RESET}"
echo -e "${CYAN}   RESUMEN DE RESULTADOS    ${RESET}"
echo -e "${CYAN}======================================================${RESET}"

echo -e "Total Tests: $TOTAL"
if [ $FAILED -eq 0 ]; then
    echo -e "${GREEN}Resultados:  $PASSED PASSED${RESET}"
    echo -e "${GREEN}🎉 ¡TU PARSER ES A PRUEBA DE BALAS! 🎉${RESET}"
else
    echo -e "${GREEN}Pasados:     $PASSED${RESET}"
    echo -e "${RED}Fallados:    $FAILED${RESET}"
    if [ $LEAKS -gt 0 ]; then
        echo -e "${RED}Leaks:       $LEAKS (Revisa tu función cleanup)${RESET}"
    fi
    exit 1
fi
