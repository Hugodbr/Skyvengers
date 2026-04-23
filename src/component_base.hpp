#pragma once
#include <tasy_engine.hpp>

struct component_base {
	tasy::engine* engine;
	tasy::component cmp_tag;
	component_base(tasy::engine* engine_) : engine(engine_), cmp_tag{} {}
};