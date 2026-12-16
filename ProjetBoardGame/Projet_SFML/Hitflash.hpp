#pragma once
#include <SFML/Graphics.hpp>
#include <cstdint>
#include <iostream>
#include <map>
#include <utility>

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
		sf::Sprite white = _sprite;
		white.setTexture(GetWhiteTexture(_sprite.getTexture()));
		_window.draw(white);
	}

private:
	static constexpr float duration = 0.12f;
	float timeLeft = 0.f;

	static const sf::Texture& GetWhiteTexture(const sf::Texture& _source)
	{
		static std::map<unsigned, sf::Texture> cache;

		auto found = cache.find(_source.getNativeHandle());
		if (found != cache.end())
		{
			return found->second;
		}

		sf::Image image = _source.copyToImage();
		for (unsigned y = 0; y < image.getSize().y; y++)
		{
			for (unsigned x = 0; x < image.getSize().x; x++)
			{
				const std::uint8_t alpha = image.getPixel({ x, y }).a;
				image.setPixel({ x, y }, sf::Color(255, 255, 255, alpha));
			}
		}

		sf::Texture white;
		if (!white.loadFromImage(image))
		{
			std::cout << "Error: white texture creation failed." << std::endl;
			return _source;
		}
		return cache.emplace(_source.getNativeHandle(), std::move(white)).first->second;
	}
};

inline HitFlash playerHitFlash;