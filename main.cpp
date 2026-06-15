#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>

struct Bola {
    float x, y, vx, vy, raio;
    sf::CircleShape forma;

    Bola(float x, float y, float vx, float vy, float r)
        : x(x), y(y), vx(vx), vy(vy), raio(r) {
        forma.setRadius(r);
        forma.setOrigin(r, r);
        forma.setFillColor(sf::Color::Green);
    }

    void atualizar(float dt) {
        x += vx * dt;
        y += vy * dt;
    }

    void tratarColisaoParede(float largura, float altura, float e) {
        if (x - raio < 0.f) { x = raio; vx = std::abs(vx) * e; }//parede esquerda
        else if (x + raio > largura) { x = largura - raio; vx = -std::abs(vx) * e; }
        if (y - raio < 0.f) { y = raio; vy = std::abs(vy) * e; }//teto
        else if (y + raio > altura) { y = altura - raio; vy = -std::abs(vy) * e; }
    }

    void resolverColisao(Bola& b, float e) {
        float dx = b.x - x;
        float dy = b.y - y;
        float distancia = std::sqrt(dx * dx + dy * dy);

        if (distancia < 1e-6f) {
            b.x += 0.5f;
            x -= 0.5f;
            return;
        }

        float sobreposicao = (raio + b.raio) - distancia;
        if (sobreposicao > 0.f) {
            float nx = dx / distancia;//cosseno
            float ny = dy / distancia;//seno
            float separacao = sobreposicao * 0.5f + 0.001f;

            x -= nx * separacao;
            y -= ny * separacao;
            b.x += nx * separacao;
            b.y += ny * separacao;

            float v1n = vx * nx + vy * ny;
            float v2n = b.vx * nx + b.vy * ny;


            float v1n_novo = (1.f - e) / 2.f * v1n + (1.f + e) / 2.f * v2n;
            float v2n_novo = (1.f + e) / 2.f * v1n + (1.f - e) / 2.f * v2n;

            float dv1n = v1n_novo - v1n;
            float dv2n = v2n_novo - v2n;

            vx += dv1n * nx;
            vy += dv1n * ny;
            b.vx += dv2n * nx;
            b.vy += dv2n * ny;
        }
    }
};


float gerarFloatAleatorio(float min, float max) {
    return min + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / (max - min)));
}

int main() {
    const int largura = 800;
    const int altura = 600;
    const float restituicao = 1.0;
    const float dt = 0.008f;

    sf::RenderWindow janela(sf::VideoMode(largura, altura), "Simulador");
    janela.setFramerateLimit(60);

    std::vector<Bola> bolas;
    
    std::srand(static_cast<unsigned>(std::time(nullptr)));

 
    for (int i = 0; i < 10; ++i) {
        float posX = gerarFloatAleatorio(50.f, largura - 50.f);
        float posY = gerarFloatAleatorio(50.f, altura - 50.f);
        float velX = gerarFloatAleatorio(-250.f, 250.f);
        float velY = gerarFloatAleatorio(-250.f, 250.f);
        
        bolas.emplace_back(posX, posY, velX, velY, 15.f);
    }

    while (janela.isOpen()) {
        sf::Event evento;
        while (janela.pollEvent(evento)) {
            if (evento.type == sf::Event::Closed) janela.close();
            if (evento.type == sf::Event::KeyPressed && evento.key.code == sf::Keyboard::Escape) janela.close();
        }

        for (auto& b : bolas) {
            b.atualizar(dt);
            b.tratarColisaoParede(largura, altura, restituicao);
        }

        for (size_t i = 0; i < bolas.size(); ++i) {
            for (size_t j = i + 1; j < bolas.size(); ++j) {
                bolas[i].resolverColisao(bolas[j], restituicao);
            }
        }

        janela.clear(sf::Color::Black);
        
        for (auto& b : bolas) {
            b.forma.setPosition(b.x, b.y);
            janela.draw(b.forma);
        }
        
        janela.display();
    }

    return 0;
}
