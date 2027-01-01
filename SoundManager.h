#pragma once

#include <SFML/Audio.hpp>
#include <array>
#include <memory>
#include <string>
#include <unordered_map>

// Centralized audio buffer cache + fixed-size sf::Sound voice pool.
// Prevents exceeding OpenAL's 256 simultaneous source limit when hundreds of
// plants, projectiles, and zombies exist across levels.
class SoundSystem
{
public:
	static constexpr std::size_t MAX_VOICES = 32;

	static SoundSystem& instance()
	{
		static SoundSystem sys;
		return sys;
	}

	const sf::SoundBuffer* getBuffer(const std::string& filename)
	{
		auto it = buffers.find(filename);
		if (it != buffers.end())
		{
			return it->second.get();
		}

		auto buf = std::make_unique<sf::SoundBuffer>();
		if (!buf->loadFromFile(filename))
		{
			return nullptr;
		}

		const sf::SoundBuffer* raw = buf.get();
		buffers.emplace(filename, std::move(buf));
		return raw;
	}

	void play(const sf::SoundBuffer* buffer, float volume)
	{
		if (!buffer)
			return;

		// Prefer an idle voice first
		for (std::size_t i = 0; i < MAX_VOICES; ++i)
		{
			std::size_t idx = (nextVoice + i) % MAX_VOICES;
			if (voices[idx].getStatus() == sf::Sound::Stopped)
			{
				voices[idx].setBuffer(*buffer);
				voices[idx].setVolume(volume);
				voices[idx].play();
				nextVoice = (idx + 1) % MAX_VOICES;
				return;
			}
		}

		// All voices busy: recycle round-robin slot
		sf::Sound& slot = voices[nextVoice];
		slot.stop();
		slot.setBuffer(*buffer);
		slot.setVolume(volume);
		slot.play();
		nextVoice = (nextVoice + 1) % MAX_VOICES;
	}

private:
	SoundSystem() = default;

	~SoundSystem()
	{
		for (auto& v : voices)
		{
			v.stop();
			v.resetBuffer();
		}
	}

	// Declared before `voices` so `voices` are destroyed before `buffers`
	std::unordered_map<std::string, std::unique_ptr<sf::SoundBuffer>> buffers;
	std::array<sf::Sound, MAX_VOICES> voices;
	std::size_t nextVoice = 0;
};

class SharedSoundBuffer
{
public:
	bool loadFromFile(const std::string& filename)
	{
		buffer = SoundSystem::instance().getBuffer(filename);
		return buffer != nullptr;
	}

	const sf::SoundBuffer* get() const
	{
		return buffer;
	}

private:
	const sf::SoundBuffer* buffer = nullptr;
};

class SharedSound
{
public:
	void setBuffer(const SharedSoundBuffer& buf)
	{
		buffer = buf.get();
	}

	void setVolume(float vol)
	{
		volume = vol;
	}

	void play()
	{
		SoundSystem::instance().play(buffer, volume);
	}

private:
	const sf::SoundBuffer* buffer = nullptr;
	float volume = 100.f;
};
