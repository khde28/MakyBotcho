
#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include <vector>
#include <string>
#include <algorithm>

class Pseudocode {

private:

    struct Linea {
        std::string texto;
        int sangria;
        sf::Color color;
        bool activa;
    };

    std::vector<Linea> lineas;

    float desplazamiento = 0.f;
    float tamFuente = 17.f;

    const sf::Color colorMovimiento =
        sf::Color(147, 197, 253);

    const sf::Color colorControl =
        sf::Color(251, 191, 36);

    const sf::Color colorFuncion =
        sf::Color(192, 132, 252);

    const sf::Color colorComentario =
        sf::Color(130, 148, 170);

    // Recuperar la instruccion original
    int recuperarCodigo(int codigo, int anterior) {
        return codigo == 7 ? anterior : codigo;
    }

    // Agregar una linea de pseudocodigo
    void agregarLinea(
        const std::string& texto,
        int sangria,
        sf::Color color,
        bool activa = false
    ) {
        lineas.push_back({
            texto,
            sangria,
            color,
            activa
        });
    }

    // Convertir instrucciones de movimiento
    std::string nombreInstruccion(int codigo) {

        switch (codigo) {
            case 1:
                return "Avanzar()";

            case 2:
                return "GirarDerecha()";

            case 3:
                return "GirarIzquierda()";

            case 5:
                return "F1()";

            default:
                return "";
        }
    }

    // Generar instrucciones de bloques secundarios
    template <size_t N>
    void agregarBloque(
        const std::array<int, N>& bloque,
        int anterior,
        int sangria,
        bool ejecutando
    ) {

        bool tieneInstrucciones = false;

        for (size_t i = 0; i < N; i++) {

            int codigo = recuperarCodigo(
                bloque[i],
                anterior
            );

            if (codigo == 0)
                break;

            if (codigo < 1 || codigo > 3)
                continue;

            bool activa =
                ejecutando && bloque[i] == 7;

            agregarLinea(
                nombreInstruccion(codigo),
                sangria,
                colorMovimiento,
                activa
            );

            tieneInstrucciones = true;
        }

        if (!tieneInstrucciones) {
            agregarLinea(
                "// Sin instrucciones",
                sangria,
                colorComentario
            );
        }
    }

    void dibujarTexto(
        sf::RenderWindow& ventana,
        const sf::Font& fuente,
        const std::string& contenido,
        float x,
        float y,
        unsigned int tam,
        sf::Color color
    ) {

        sf::Text texto;

        texto.setFont(fuente);
        texto.setString(contenido);
        texto.setCharacterSize(tam);
        texto.setFillColor(color);
        texto.setPosition(x, y);

        ventana.draw(texto);
    }

public:

    void reiniciarVista() {
        desplazamiento = 0.f;
        tamFuente = 17.f;
    }

    // Generacion automatica del pseudocodigo
    template <
        size_t M,
        size_t F,
        size_t B,
        size_t I,
        size_t E
    >
    void generar(
        const std::array<int, M>& principal,
        const std::array<int, F>& funcion,
        const std::array<int, B>& bucle,
        const std::array<int, I>& bloqueIf,
        const std::array<int, E>& bloqueElse,
        int repeticiones,
        bool ejecutando,
        int lastMain,
        int lastF1,
        int lastBucle,
        int lastIf,
        int lastElse
    ) {

        lineas.clear();

        bool existeF1 = false;
        bool ejecutandoF1 = false;
        bool programaVacio = true;

        // ==============================
        // PROGRAMA PRINCIPAL
        // ==============================

        agregarLinea(
            "PROGRAMA PRINCIPAL",
            0,
            colorFuncion
        );

        for (size_t i = 0; i < M; i++) {

            int codigo = recuperarCodigo(
                principal[i],
                lastMain
            );

            if (codigo == 0)
                break;

            programaVacio = false;

            bool activa =
                ejecutando && principal[i] == 7;

            // MOVIMIENTOS
            if (codigo >= 1 && codigo <= 3) {

                agregarLinea(
                    nombreInstruccion(codigo),
                    1,
                    colorMovimiento,
                    activa
                );
            }

            // FUNCION F1
            else if (codigo == 5) {

                existeF1 = true;

                if (activa)
                    ejecutandoF1 = true;

                agregarLinea(
                    "F1()",
                    1,
                    colorFuncion,
                    activa
                );
            }

            // BUCLE
            else if (codigo == 6) {

                agregarLinea(
                    "REPETIR " +
                    std::to_string(repeticiones) +
                    " VECES",
                    1,
                    colorControl,
                    activa
                );

                agregarBloque(
                    bucle,
                    lastBucle,
                    2,
                    activa
                );

                agregarLinea(
                    "FIN REPETIR",
                    1,
                    colorControl
                );
            }

            // CONDICIONAL
            else if (codigo == 4) {

                agregarLinea(
                    "SI semaforo permite ENTONCES",
                    1,
                    colorControl,
                    activa
                );

                agregarBloque(
                    bloqueIf,
                    lastIf,
                    2,
                    activa
                );

                agregarLinea(
                    "SINO",
                    1,
                    colorControl
                );

                agregarBloque(
                    bloqueElse,
                    lastElse,
                    2,
                    activa
                );

                agregarLinea(
                    "FIN SI",
                    1,
                    colorControl
                );
            }
        }

        if (programaVacio) {
            agregarLinea(
                "// Agrega instrucciones al programa",
                1,
                colorComentario
            );
        }

        agregarLinea(
            "FIN PROGRAMA",
            0,
            colorFuncion
        );

        // ==============================
        // DEFINICION DE LA FUNCION F1
        // ==============================

        // Mostrar F1 incluso si aun no fue
        // llamada desde el programa principal.
        for (int codigo : funcion) {

            if (codigo != 0) {
                existeF1 = true;
                break;
            }
        }

        if (existeF1) {

            agregarLinea(
                "",
                0,
                sf::Color::White
            );

            agregarLinea(
                "FUNCION F1()",
                0,
                colorFuncion
            );

            agregarBloque(
                funcion,
                lastF1,
                1,
                ejecutandoF1
            );

            agregarLinea(
                "FIN FUNCION",
                0,
                colorFuncion
            );
        }
    }

    // ==============================
    // CONTROLES DEL PSEUDOCODIGO
    // ==============================

    void procesarEvento(const sf::Event& evento) {

        if (evento.type ==
            sf::Event::MouseWheelScrolled) {

            desplazamiento -=
                evento.mouseWheelScroll.delta * 65.f;
        }

        if (evento.type == sf::Event::KeyPressed) {

            if (evento.key.code == sf::Keyboard::Up)
                desplazamiento -= 65.f;

            if (evento.key.code == sf::Keyboard::Down)
                desplazamiento += 65.f;

            if (evento.key.code == sf::Keyboard::Add)
                tamFuente = std::min(
                    25.f,
                    tamFuente + 1.f
                );

            if (evento.key.code == sf::Keyboard::Subtract)
                tamFuente = std::max(
                    12.f,
                    tamFuente - 1.f
                );

            if (evento.key.code == sf::Keyboard::Home)
                reiniciarVista();
        }
    }

    // ==============================
    // DIBUJAR PSEUDOCODIGO
    // ==============================

    void dibujar(
        sf::RenderWindow& ventana,
        const sf::Font& fuente
    ) {

        float ancho =
            static_cast<float>(ventana.getSize().x);

        float alto =
            static_cast<float>(ventana.getSize().y);

        const float inicioY = 120.f;
        const float altoLinea = tamFuente + 12.f;

        const float altoContenido =
            lineas.size() * altoLinea + 30.f;

        const float altoDisponible =
            std::max(1.f, alto - inicioY - 45.f);

        const float maxScroll =
            std::max(
                0.f,
                altoContenido - altoDisponible
            );

        desplazamiento = std::max(
            0.f,
            std::min(desplazamiento, maxScroll)
        );

        // Vista independiente para recortar
        // el contenido del editor.
        sf::View vistaCodigo(
            sf::FloatRect(
                0.f,
                desplazamiento,
                ancho,
                altoDisponible
            )
        );

        vistaCodigo.setViewport(
            sf::FloatRect(
                0.f,
                inicioY / alto,
                1.f,
                altoDisponible / alto
            )
        );

        ventana.setView(vistaCodigo);

        // Fondo del editor
        sf::RectangleShape fondo({
            ancho,
            altoDisponible
        });

        fondo.setPosition(
            0.f,
            desplazamiento
        );

        fondo.setFillColor(
            sf::Color(13, 20, 32)
        );

        ventana.draw(fondo);

        // Columna de numeros de linea
        sf::RectangleShape columna({
            58.f,
            altoDisponible
        });

        columna.setPosition(
            0.f,
            desplazamiento
        );

        columna.setFillColor(
            sf::Color(21, 30, 45)
        );

        ventana.draw(columna);

        // Dibujar cada linea
        for (size_t i = 0; i < lineas.size(); i++) {

            const Linea& linea = lineas[i];

            float y =
                15.f + i * altoLinea;

            // Resaltado de instruccion activa
            if (linea.activa) {

                sf::RectangleShape resaltado({
                    ancho - 65.f,
                    altoLinea
                });

                resaltado.setPosition(
                    60.f,
                    y - 3.f
                );

                resaltado.setFillColor(
                    sf::Color(20, 83, 45)
                );

                ventana.draw(resaltado);

                sf::RectangleShape indicador({
                    4.f,
                    altoLinea
                });

                indicador.setPosition(
                    60.f,
                    y - 3.f
                );

                indicador.setFillColor(
                    sf::Color(100, 255, 150)
                );

                ventana.draw(indicador);
            }

            // Numero de linea
            dibujarTexto(
                ventana,
                fuente,
                std::to_string(i + 1),
                15.f,
                y,
                static_cast<unsigned int>(
                    tamFuente - 3.f
                ),
                sf::Color(100, 116, 139)
            );

            // Guias verticales de sangria
            for (int j = 0; j < linea.sangria; j++) {

                sf::RectangleShape guia({
                    1.f,
                    altoLinea
                });

                guia.setPosition(
                    78.f + j * 28.f,
                    y - 3.f
                );

                guia.setFillColor(
                    sf::Color(45, 58, 75)
                );

                ventana.draw(guia);
            }

            // Texto del pseudocodigo
            float x =
                80.f + linea.sangria * 28.f;

            sf::Color color = linea.activa
                ? sf::Color(134, 239, 172)
                : linea.color;

            dibujarTexto(
                ventana,
                fuente,
                linea.texto,
                x,
                y,
                static_cast<unsigned int>(tamFuente),
                color
            );
        }

        // Restaurar la vista original
        ventana.setView(
            ventana.getDefaultView()
        );

        // Barra inferior
        sf::RectangleShape barra({
            ancho,
            35.f
        });

        barra.setPosition(
            0.f,
            alto - 35.f
        );

        barra.setFillColor(
            sf::Color(27, 39, 58)
        );

        ventana.draw(barra);

        dibujarTexto(
            ventana,
            fuente,
            std::to_string(lineas.size()) +
            " lineas | Rueda: desplazar | +/-: texto",
            20.f,
            alto - 27.f,
            13,
            sf::Color(165, 185, 210)
        );

        // Barra de desplazamiento
        if (maxScroll > 0.f) {

            float altoBarra = std::max(
                30.f,
                altoDisponible *
                altoDisponible / altoContenido
            );

            float recorrido =
                altoDisponible - altoBarra;

            float posicion =
                desplazamiento / maxScroll;

            sf::RectangleShape scroll({
                5.f,
                altoBarra
            });

            scroll.setPosition(
                ancho - 10.f,
                inicioY + posicion * recorrido
            );

            scroll.setFillColor(
                sf::Color(100, 116, 139)
            );

            ventana.draw(scroll);
        }
    }
};
