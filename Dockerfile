# ── Стадия 1: сборка и тестирование ──────────────────────────────────────────
FROM ubuntu:22.04 AS builder

RUN apt-get update && apt-get install -y \
    cmake \
    g++ \
    libgtest-dev \
    && rm -rf /var/lib/apt/lists/*

# Собираем и устанавливаем GoogleTest из системного пакета
RUN cd /usr/src/googletest && \
    cmake -B /tmp/gtest-build && \
    cmake --build /tmp/gtest-build && \
    cmake --install /tmp/gtest-build && \
    rm -rf /tmp/gtest-build

WORKDIR /app
COPY . .

# Сборка проекта
RUN cmake -S . -B build && cmake --build build

# Запуск всех тестов — сборка прерывается если тесты не прошли
RUN ./build/tests/unit_tests
RUN ./build/tests/scenario_basic
RUN ./build/tests/scenario_transaction
RUN ./build/tests/scenario_edge_cases

# ── Стадия 2: финальный образ (только бинарник, без исходников и сборки) ─────
FROM ubuntu:22.04

WORKDIR /app
COPY --from=builder /app/build/target_exec .

EXPOSE 8080

# Порт передаётся как аргумент командной строки при запуске контейнера.
# По умолчанию — 8080. Переопределяется: docker run kvstore 9090
ENTRYPOINT ["./target_exec"]
CMD ["8080"]
