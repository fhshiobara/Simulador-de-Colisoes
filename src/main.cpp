#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <random>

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
        if (x - raio < 0.f) { x = raio; vx = std::abs(vx) * e; }
        else if (x + raio > largura) { x = largura - raio; vx = -std::abs(vx) * e; }
        if (y - raio < 0.f) { y = raio; vy = std::abs(vy) * e; }
        else if (y + raio > altura) { y = altura - raio; vy = -std::abs(vy) * e; }
    }

    void resolverColisao(Bola& b, float e) {
        float dx = b.x - x;
        float dy = b.y - y;
        float distancia = std::sqrt(dx * dx + dy * dy);

        if (distancia < 1e-6f) {
            b.x += 0.5f; x -= 0.5f;
            return;
        }

        float sobreposicao = (raio + b.raio) - distancia;
        if (sobreposicao > 0.f) {
            float nx = dx / distancia;
            float ny = dy / distancia;
            float separacao = sobreposicao * 0.5f + 0.001f;

            x -= nx * separacao;
            y -= ny * separacao;
            b.x += nx * separacao;
            b.y += ny * separacao;

            float v1n = vx * nx + vy * ny;
            float v2n = b.vx * nx + b.vy * ny;

            if (v1n <= v2n) return;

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


int main() {
    const int largura = 800;
    const int altura = 600;
    const float restituicao = 0.9f;
    const float dt = 0.016f;

    sf::RenderWindow janela(sf::VideoMode(largura, altura), "Simulador Fisico Simples");
    janela.setFramerateLimit(60);

    std::vector<Bola> bolas;
    std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<float> posDistX(50.f, largura - 50.f);
    std::uniform_real_distribution<float> posDistY(50.f, altura - 50.f);
    std::uniform_real_distribution<float> velDist(-250.f, 250.f);

    for (int i = 0; i < 20; ++i) {
        bolas.emplace_back(posDistX(rng), posDistY(rng), velDist(rng), velDist(rng), 15.f);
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
