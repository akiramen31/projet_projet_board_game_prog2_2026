#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>

class HitFlash
{
public:
	void Trigger() { timeLeft = duration; }
	void Reset() { timeLeft = 0.f; }
	void Update(float _dt) { if (timeLeft > 0.f) timeLeft -= _dt; }
	bool IsActive() const { return timeLeft > 0.f; }

	void Draw(sf::RenderWindow& _window, const sf::Sprite& _sprite) const
	{
		if (!IsActive())
		{
			_window.draw(_sprite);
			return;
		}
		sf::Shader* shader = GetShader();
		if (shader == nullptr)
		{
			_window.draw(_sprite);
			return;
		}
		_window.draw(_sprite, shader);
	}

private:
	static constexpr float duration = 0.12f;
	float timeLeft = 0.f;

	static sf::Shader* GetShader()
	{
		static sf::Shader shader;
		static const bool loaded = []()
			{
				if (!shader.loadFromFile("White_Flash.frag", sf::Shader::Type::Fragment))
				{
					std::cout << "Error: cannot load white.frag" << std::endl;
					return false;
				}
				shader.setUniform("texture", sf::Shader::CurrentTexture);
				return true;
			}
		();

		return loaded ? &shader : nullptr;
	}
};

inline HitFlash playerHitFlash;