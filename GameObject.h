#pragma once
#include <vector>

class GameObject
{
protected:
	bool isAlive_;	//オブジェクトが生きているかどうか
public:
	GameObject();
	virtual ~GameObject();
	virtual void Update() = 0;
	virtual void Draw() = 0;
	bool isAlive(){ return isAlive_; }	// ゲームオブジェクトが生きているかどうか
	void SetAlive(bool alive) { isAlive_ = alive; }
};

extern std::vector<GameObject*> gameObjects;
extern std::vector<GameObject*> newObjects;

inline void AddGameObject(GameObject* obj)
{
	newObjects.push_back(obj); // ゲームオブジェクトをベクターに追加
}
