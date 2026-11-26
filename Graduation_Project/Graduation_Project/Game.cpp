#include "Game.h"
#include "GameObject.h"
#include "Scene.h"

#include <memory>
#include <cassert>

#include "DxLib.h"

bool Game::Initialize()
{
    auto parent = std::make_unique<GameObject>("Parent");
    auto child = std::make_unique<GameObject>("Child");

    GameObject* childPtr = child.get();

    parent->AddChild(std::move(child));

    // 初期位置を設定
    parent->GetTransform().SetPosition({ 10.0f, 0.0f, 0.0f });
    childPtr->GetTransform().SetPosition({ 5.0f, 0.0f, 0.0f });

    // 1回目のワールド行列取得
    Matrix4x4 firstMatrix = childPtr->GetWorldMatrix();
    printf("First World X: %f\n", firstMatrix.m[0][3]);
    assert(std::abs(firstMatrix.m[0][3] - 15.0f) < 0.001f);

    // 親の位置を変更
    parent->GetTransform().SetPosition({ 20.0f, 0.0f, 0.0f });

    // 2回目のワールド行列取得
    Matrix4x4 secondMatrix = childPtr->GetWorldMatrix();
    printf("Second World X: %f\n", secondMatrix.m[0][3]);
    assert(std::abs(secondMatrix.m[0][3] - 25.0f) < 0.001f);

    return true;
}

void Game::Update(float deltaTime)
{
    // ゲーム内の更新処理をここに実装する
}

void Game::Render()
{
    // ゲーム画面の描画処理
    DrawString(20,20,"YEngine Start!",GetColor(255, 255, 255));
}

void Game::Finalize()
{
    // ゲーム固有の終了処理
}
