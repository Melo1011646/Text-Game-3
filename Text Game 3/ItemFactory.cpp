// ItemFactory.cpp

#include "Item.h"


// 몬스터 재료
Item CreateSlimeGel()
{
	Item item;

	item.name = "슬라임 젤";
	item.price = 30;
	item.effectType = ITEM_EFFECT_NONE;
	item.effectValue = 0;

	return item;
}

Item CreateGoblinEar()
{
	Item item;

	item.name = "고블린의 귀";
	item.price = 55;
	item.effectType = ITEM_EFFECT_NONE;
	item.effectValue = 0;

	return item;
}

Item CreateUnknownItem()
{
	Item item;

	item.name = "알 수 없는 아이템";
	item.price = 0;
	item.effectType = ITEM_EFFECT_NONE;
	item.effectValue = 0;

	return item;
}

Item CreateDropItem(std::string enemyName)
{
	if (enemyName == "슬라임")
	{
		return CreateSlimeGel();
	}
	else if (enemyName == "고블린")
	{
		return CreateGoblinEar();
	}

	return CreateUnknownItem();
}



// 포션 종류
Item CreateHPPotion()
{
	Item item;

	item.name = "HP포션";
	item.price = 150;
	item.effectType = ITEM_EFFECT_HP_RECOVER;
	item.effectValue = 50;

	return item;
}

Item CreateMPPotion()
{
	Item item;

	item.name = "MP포션";
	item.price = 200;
	item.effectType = ITEM_EFFECT_MP_RECOVER;
	item.effectValue = 50;

	return item;
}

Item CreateStaminaPotion()
{
	Item item;

	item.name = "스태미나포션";
	item.price = 60;
	item.effectType = ITEM_EFFECT_NONE;
	item.effectValue = 0;

	return item;
}



// 재료 종류
Item CreateHerb()
{
	Item item;

	item.name = "허브";
	item.price = 10;
	item.effectType = ITEM_EFFECT_NONE;
	item.effectValue = 0;

	return item;
}

Item CreateManaHerb()
{
	Item item;

	item.name = "마나풀";
	item.price = 10;
	item.effectType = ITEM_EFFECT_NONE;
	item.effectValue = 0;

	return item;
}

Item CreateClearWater()
{
	Item item;

	item.name = "맑은물";
	item.price = 5;
	item.effectType = ITEM_EFFECT_NONE;
	item.effectValue = 0;

	return item;
}

Item CreateBerry()
{
	Item item;

	item.name = "베리";
	item.price = 8;
	item.effectType = ITEM_EFFECT_NONE;
	item.effectValue = 0;

	return item;
}