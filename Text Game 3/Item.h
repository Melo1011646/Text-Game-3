// Item.h

#pragma once

#include <iostream>
#include <string>

enum ItemEffectType
{
	ITEM_EFFECT_NONE,
	ITEM_EFFECT_HP_RECOVER,
	ITEM_EFFECT_MP_RECOVER,
	ITEM_EFFECT_STAMINA_RECOVER
};

struct Item
{
	std::string name;
	int price;
	ItemEffectType effectType;
	int effectValue;

	void PrintInfo() const;
};

Item CreateDropItem(std::string enemyName);