#include "GameState.h"

void GameState::capture(const Paletka& p, const Pilka& b, const std::vector<Blok>& s)
{
    float palX = p.getX();
    float palY = p.getY();
    float pilX = b.getX();
    float pilY = b.getY();
    float pilVX = b.getVX();
    float pilVY = b.getVY();

    paddlePosition = {palX, palY};
    ballPosition = {pilX, pilY};
    ballVelocity = {pilVX, pilVY};

    blocks.clear();

    for(int i = 0; i < s.size(); i++)
    {
        float blokX = s[i].getPosition().x;
        float blokY = s[i].getPosition().y;
        int hp = s[i].getHP();
        blocks.emplace_back(blokX, blokY, hp);
    }
    
}

bool GameState::saveToFile(const std::string& filename)
{
    std::ofstream file(filename);

    if(!file.is_open())
    {
        return false;
    }

    file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
    file << "BALL " <<ballPosition.x << " " << ballPosition.y << " " << ballVelocity.x << " " << ballVelocity.y << "\n";
    file << "BLOCKS_COUNT " << blocks.size() << "\n";
    for (const auto& block : blocks)
    {
        file << block.x << " " << block.y << " " << block.hp << "\n";
    }
    file.close();
    return true;
}

bool GameState::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);

    if(!file.is_open())
    {
        return false;
    }

    std::string label;

    if(file >> label >> paddlePosition.x >> paddlePosition.y)
    {

    } 

    if (file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y)
    {

    }

    int blocksCount;
    file >> label >> blocksCount;

    blocks.clear();
    for (int i = 0; i < blocksCount; i++)
    {
        float x, y;
        int hp;
        file >> x >> y >> hp;
        blocks.push_back({x, y, hp});
    }

    file.close();
    return true;
}

void GameState::apply(Paletka&p, Pilka& b, std::vector<Blok>& bloki)
{
    p.setPosition(paddlePosition);
    b.reset(ballPosition, ballVelocity);
    bloki.clear();
    sf::Vector2f size(131.f, 25.f);
    for (const auto& data : blocks)
    {
        bloki.emplace_back(sf::Vector2f(data.x, data.y), size, data.hp);
    }
}
