#include "Game.hpp"

#include <algorithm>
#include <optional>
#include <string>

namespace {
constexpr int START_LIVES = 3;
constexpr float FISH_HALF = 14.0f;
constexpr float INVULNERABLE_TIME = 1.5f;
} // namespace

bool Game::init() {
  if (!m_level.load("assets/fase1.csv"))
    return false;

  sf::Vector2u size = m_level.pixelSize();
  m_window.create(sf::VideoMode(size), "Game");
  m_window.setFramerateLimit(60);

  sf::View view(sf::FloatRect({0.f, 0.f}, {float(size.x), float(size.y)}));
  m_window.setView(view);

  m_start = m_level.tiles().toWorld(2, 10);
  reset();

  return true;
}

void Game::reset() {
  const LevelMarkers &marks = m_level.markers();

  m_state = State::Playing;
  m_lives = START_LIVES;
  m_score = 0;
  m_invulnerable = 0.f;
  m_fish = marks.fish;
  m_totalFish = int(m_fish.size());
  m_shots.clear();

  m_enemies.clear();
  for (const Vector2D &p : marks.patrols)
    m_enemies.emplace_back(Enemy::Kind::Patrol, p);
  for (const Vector2D &p : marks.shooters)
    m_enemies.emplace_back(Enemy::Kind::Shooter, p);

  m_player = Player(m_start);
}

void Game::loseLife() {
  m_lives--;
  m_shots.clear();
  if (m_lives <= 0) {
    m_state = State::Lost;
    return;
  }
  m_player = Player(m_start);
  m_invulnerable = INVULNERABLE_TIME;
}

void Game::run() {
  sf::Clock clock;
  float acc = 0.f;
  const float DT = 1.f / 60.f;

  while (m_window.isOpen()) {
    processEvents();

    // Run the simulation in fixed steps of DT seconds.
    acc += std::min(clock.restart().asSeconds(), 0.25f);
    while (acc >= DT) {
      update(DT);
      acc -= DT;
    }

    render();
  }
}

void Game::processEvents() {
  while (const std::optional event = m_window.pollEvent()) {
    if (event->is<sf::Event::Closed>())
      m_window.close();
    else if (const auto *key = event->getIf<sf::Event::KeyPressed>()) {
      if (key->code == sf::Keyboard::Key::R)
        reset();
      else if (key->code == sf::Keyboard::Key::Escape)
        m_window.close();
    }
  }
}

void Game::update(float dt) {
  if (m_state != State::Playing)
    return;

  const TileMap &map = m_level.tiles();
  m_player.update(dt, map);
  m_invulnerable = std::max(0.f, m_invulnerable - dt);

  const Vector2D playerPos = m_player.body.position;
  for (Enemy &enemy : m_enemies)
    enemy.update(dt, map, playerPos, m_shots);
  for (Projectile &shot : m_shots)
    shot.update(dt, map);
  m_shots.erase(std::remove_if(m_shots.begin(), m_shots.end(),
                               [](const Projectile &s) { return !s.alive; }),
                m_shots.end());

  const AABB playerBox = m_player.bounds();

  // Fish: collect and score.
  for (size_t i = 0; i < m_fish.size();) {
    const Vector2D &f = m_fish[i];
    const AABB box{{f.x - FISH_HALF, f.y - FISH_HALF},
                   {f.x + FISH_HALF, f.y + FISH_HALF}};
    if (playerBox.intersects(box)) {
      m_score++;
      m_fish.erase(m_fish.begin() + i);
    } else {
      i++;
    }
  }

  // Exit: win.
  const Vector2D &ex = m_level.markers().exit;
  const AABB exitBox{{ex.x - TILE_SIZE * 0.5f, ex.y - TILE_SIZE * 0.5f},
                     {ex.x + TILE_SIZE * 0.5f, ex.y + TILE_SIZE * 0.5f}};
  if (playerBox.intersects(exitBox)) {
    m_state = State::Won;
    return;
  }

  // Enemies and projectiles: lose a life.
  if (m_invulnerable > 0.f)
    return;
  for (const Enemy &enemy : m_enemies)
    if (playerBox.intersects(enemy.bounds())) {
      loseLife();
      return;
    }
  for (const Projectile &shot : m_shots)
    if (playerBox.intersects(shot.bounds())) {
      loseLife();
      return;
    }
}

void Game::drawHud() {
  for (int i = 0; i < m_lives; i++) {
    sf::RectangleShape heart({22.f, 22.f});
    heart.setPosition({76.f + i * 30.f, 12.f});
    heart.setFillColor(sf::Color(220, 30, 60));
    m_window.draw(heart);
  }
  for (int i = 0; i < m_totalFish; i++) {
    sf::CircleShape icon(8.f);
    icon.setPosition({76.f + i * 22.f, 44.f});
    icon.setFillColor(i < m_score ? sf::Color(60, 160, 230)
                                  : sf::Color(200, 200, 200));
    m_window.draw(icon);
  }
}

void Game::render() {
  m_window.clear(sf::Color(235, 245, 255));

  m_level.draw(m_window);

  for (const Vector2D &f : m_fish) {
    sf::CircleShape fish(FISH_HALF);
    fish.setOrigin({FISH_HALF, FISH_HALF});
    fish.setPosition({f.x, f.y});
    fish.setFillColor(sf::Color(60, 160, 230));
    m_window.draw(fish);
  }

  for (const Enemy &enemy : m_enemies)
    enemy.draw(m_window);
  for (const Projectile &shot : m_shots)
    shot.draw(m_window);

  // Blink while invulnerable after losing a life.
  if (m_invulnerable <= 0.f || int(m_invulnerable * 10) % 2 == 0)
    m_player.draw(m_window);

  drawHud();

  if (m_state != State::Playing) {
    sf::RectangleShape overlay(
        {float(m_level.pixelSize().x), float(m_level.pixelSize().y)});
    overlay.setFillColor(m_state == State::Won ? sf::Color(40, 170, 70, 150)
                                               : sf::Color(190, 30, 30, 150));
    m_window.draw(overlay);
  }

  std::string title = "Gato | Vidas: " + std::to_string(m_lives) +
                      " | Peixes: " + std::to_string(m_score) + "/" +
                      std::to_string(m_totalFish);
  if (m_state == State::Won)
    title += " | VENCEU! (R reinicia)";
  else if (m_state == State::Lost)
    title += " | PERDEU! (R reinicia)";
  m_window.setTitle(title);

  m_window.display();
}
