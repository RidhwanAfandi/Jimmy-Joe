#include "Book.h"

Book::Book() : GameObject(TYPE_BOOK)
{
	scale = { 50.0f,50.0f };
}


void Book::Start()
{

}

void Book::Update()
{

}

void Book::OnCollision(GameObject* collided)
{
	UNREFERENCED_PARAMETER(collided);
}

void Book::PostCollision(GameObject* collided)
{
	UNREFERENCED_PARAMETER(collided);
}


void Book::Destroy()
{

}
