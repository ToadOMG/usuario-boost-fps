#include <Geode/Geode.hpp>
#include <Geode/modify/CCDirector.hpp>

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <string>

using namespace geode::prelude;

namespace {
	using Clock = std::chrono::steady_clock;

	struct State {
		// medición de FPS
		Clock::time_point last{};
		bool hasLast = false;
		double accum = 0.0;   // segundos acumulados desde la última actualización del texto
		int frames = 0;       // fotogramas contados en ese tiempo
		double worst = 0.0;   // fotograma más lento (segundos) en ese tiempo

		// contador en pantalla
		CCLabelBMFont* label = nullptr;
		bool show = false;

		// límite de FPS
		bool intervalSaved = false;
		double originalInterval = 0.0;
		int64_t appliedCap = 0;

		// limpieza de memoria
		bool wasInLevel = false;
		double cleanupTimer = -1.0; // < 0 = no hay limpieza pendiente
	};

	State& state() {
		static State s;
		return s;
	}

	template <class T>
	T setting(char const* key) {
		return Mod::get()->getSettingValue<T>(key);
	}

	// ---------- límite de FPS ----------

	void applyFrameCap(bool inLevel) {
		auto& s = state();
		auto director = CCDirector::get();
		if (!director) return;

		int64_t cap = setting<int64_t>(inLevel ? "fps-cap-level" : "fps-cap-menu");
		if (cap > 0 && cap < 15) cap = 15; // protección: nunca menos de 15 FPS

		if (cap > 0) {
			if (!s.intervalSaved) {
				s.originalInterval = director->getAnimationInterval();
				s.intervalSaved = true;
			}
			if (s.appliedCap != cap) {
				director->setAnimationInterval(1.0 / static_cast<double>(cap));
				s.appliedCap = cap;
			}
		}
		else if (s.intervalSaved) {
			director->setAnimationInterval(s.originalInterval);
			s.intervalSaved = false;
			s.appliedCap = 0;
		}
	}

	// ---------- contador en pantalla ----------

	void createLabelIfNeeded() {
		auto& s = state();
		if (s.label) return;
		s.label = CCLabelBMFont::create("FPS: --", "bigFont.fnt");
		s.label->retain(); // lo conservamos nosotros para moverlo entre escenas
		s.label->setID("fps-label"_spr);
	}

	void attachToRunningScene() {
		auto& s = state();
		if (!s.label) return;
		auto scene = CCDirector::get()->getRunningScene();
		if (!scene) return;
		if (s.label->getParent() != scene) {
			s.label->removeFromParentAndCleanup(false);
			scene->addChild(s.label, 100000);
		}
	}

	void layoutLabel() {
		auto& s = state();
		auto win = CCDirector::get()->getWinSize();
		auto pos = setting<std::string>("fps-position");
		bool top = pos.starts_with("Arriba");
		bool left = pos.ends_with("izquierda");
		float const margin = 8.f;

		s.label->setAnchorPoint({ left ? 0.f : 1.f, top ? 1.f : 0.f });
		s.label->setPosition({
			left ? margin : win.width - margin,
			top ? win.height - margin : margin
		});
	}

	void refreshLabel(double fps, double worstFrame, bool inLevel) {
		auto& s = state();

		s.show = setting<bool>("show-fps");
		if (!s.show) {
			if (s.label) s.label->setVisible(false);
			return;
		}

		createLabelIfNeeded();
		attachToRunningScene();
		s.label->setVisible(true);

		char buf[96];
		if (setting<bool>("fps-details")) {
			double minFps = worstFrame > 0.0 ? 1.0 / worstFrame : fps;
			double ms = fps > 0.0 ? 1000.0 / fps : 0.0;
			std::snprintf(buf, sizeof(buf), "FPS: %.0f  Min: %.0f  %.1f ms", fps, minFps, ms);
		}
		else {
			std::snprintf(buf, sizeof(buf), "FPS: %.0f", fps);
		}
		s.label->setString(buf);

		s.label->setScale(static_cast<float>(setting<double>("fps-scale")));
		int64_t opacityPct = std::clamp<int64_t>(setting<int64_t>("fps-opacity"), 10, 100);
		s.label->setOpacity(static_cast<unsigned char>(255 * opacityPct / 100));

		if (setting<bool>("fps-color")) {
			int64_t cap = setting<int64_t>(inLevel ? "fps-cap-level" : "fps-cap-menu");
			double reference = cap > 0 ? static_cast<double>(cap) : 60.0;
			if (fps >= reference * 0.9) s.label->setColor({ 80, 255, 80 });
			else if (fps >= reference * 0.6) s.label->setColor({ 255, 220, 60 });
			else s.label->setColor({ 255, 70, 70 });
		}
		else {
			s.label->setColor({ 255, 255, 255 });
		}

		layoutLabel();
	}

	// ---------- limpieza de memoria ----------

	void freeUnusedMemory() {
		CCSpriteFrameCache::sharedSpriteFrameCache()->removeUnusedSpriteFrames();
		CCTextureCache::sharedTextureCache()->removeUnusedTextures();
		log::debug("Boost FPS: texturas sin uso liberadas");
	}

	// ---------- se ejecuta una vez por fotograma ----------

	void onFrame() {
		auto& s = state();

		auto now = Clock::now();
		double dt = 0.0;
		if (s.hasLast) {
			dt = std::chrono::duration<double>(now - s.last).count();
			s.accum += dt;
			s.frames += 1;
			s.worst = std::max(s.worst, dt);
		}
		s.last = now;
		s.hasLast = true;

		bool inLevel = PlayLayer::get() != nullptr || LevelEditorLayer::get() != nullptr;

		// cambio entre menú y nivel
		if (inLevel != s.wasInLevel) {
			applyFrameCap(inLevel);
			if (!inLevel && setting<bool>("free-memory")) {
				s.cleanupTimer = 0.75; // esperamos un momento a que el juego suelte el nivel
			}
			else if (inLevel) {
				s.cleanupTimer = -1.0;
			}
			s.wasInLevel = inLevel;
		}

		// limpieza pendiente
		if (s.cleanupTimer >= 0.0) {
			s.cleanupTimer -= dt;
			if (s.cleanupTimer < 0.0 && !inLevel) {
				freeUnusedMemory();
			}
		}

		// mantener el contador visible al cambiar de escena
		if (s.show && s.label) {
			attachToRunningScene();
		}

		// actualizar el texto 4 veces por segundo
		if (s.accum >= 0.25 && s.frames > 0) {
			double fps = static_cast<double>(s.frames) / s.accum;
			refreshLabel(fps, s.worst, inLevel);
			applyFrameCap(inLevel); // por si el usuario cambió el ajuste
			s.accum = 0.0;
			s.frames = 0;
			s.worst = 0.0;
		}
	}
}

class $modify(BoostDirector, CCDirector) {
	void drawScene() {
		CCDirector::drawScene();
		onFrame();
	}
};
