#pragma once

#include "../platform/CHGamePlatform.h"
#include "Enums.h"


// The original kept this in a Pokitto cookie. On CHGame it is a save:: record
// in flash. saveCookie() only marks it changed: flush() writes it, between
// gfx_wait() and the flush (Euchre_CH.ino), so the game can call saveCookie()
// wherever the original did.

class GameCookie {

	public:

		static constexpr uint32_t Magic = save::magic("Euch");
		static constexpr uint8_t Version = 1;

		uint8_t initialised;

	private:

		bool stickIt = false;
		bool showHands = false;
		bool showWinner = true;
		bool highlightPlayable = true;

		uint8_t numberOfPlayers = 1;
		uint8_t player2Pos = 1;
		uint8_t track = 1;

		SoundEffects sfx = SoundEffects::Both;

		static bool dirty;

	public:

		bool getShowHands()                                         { return this->showHands; }
		bool getStickIt()                                           { return this->stickIt; }
		bool getShowWinner()                                        { return this->showWinner; }
		bool getHighlightPlayable()                                 { return this->highlightPlayable; }
		uint8_t getPlayer2Pos()                                     { return this->player2Pos; }
		uint8_t getNumberOfPlayers()                                { return this->numberOfPlayers; }
		uint8_t getTrack()                                          { return this->track; }
		SoundEffects getSFX()                                       { return this->sfx; }

		void setShowHands(bool val)                                 { this->showHands = val; }
		void setStickIt(bool val)                                   { this->stickIt = val; }
		void setShowWinner(bool val)                                { this->showWinner = val; }
		void setHighlightPlayable(bool val)                         { this->highlightPlayable = val; }
		void setNumberOfPlayers(uint8_t val)                        { this->numberOfPlayers = val; }
		void setPlayer2Pos(uint8_t val)                             { this->player2Pos = val; }
		void setTrack(uint8_t val)                                  { this->track = val; }
		void setSFX(SoundEffects val)                               { this->sfx = val; }

	public:

		void initialise() {

			this->initialised = COOKIE_INITIALISED;
			this->stickIt = false;
			this->showHands = false;
			this->showWinner = true;
			this->highlightPlayable = true;
			this->player2Pos = 1;
			this->track = 1;
			this->numberOfPlayers = 1;
			this->sfx = SoundEffects::Both;

			this->saveCookie();

		}

		void load() {

			if (!save::load(Magic, Version, *this) || this->initialised != COOKIE_INITIALISED) {
				this->initialise();
			}
			else {
				dirty = false;
			}

		}

		void saveCookie() {

			dirty = true;

		}

		void flush() {

			if (dirty) {
				save::store(Magic, Version, *this);
				dirty = false;
			}

		}

		void incSFX() {

			this->sfx++;

		}

		void decSFX() {

			this->sfx--;

		}

};
