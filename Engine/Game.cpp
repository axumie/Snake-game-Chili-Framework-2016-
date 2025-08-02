/****************************************************************************************** 
 *	Chili DirectX Framework Version 16.07.20											  *	
 *	Game.cpp																			  *
 *	Copyright 2016 PlanetChili.net <http://www.planetchili.net>							  *
 *																						  *
 *	This file is part of The Chili DirectX Framework.									  *
 *																						  *
 *	The Chili DirectX Framework is free software: you can redistribute it and/or modify	  *
 *	it under the terms of the GNU General Public License as published by				  *
 *	the Free Software Foundation, either version 3 of the License, or					  *
 *	(at your option) any later version.													  *
 *																						  *
 *	The Chili DirectX Framework is distributed in the hope that it will be useful,		  *
 *	but WITHOUT ANY WARRANTY; without even the implied warranty of						  *
 *	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the						  *
 *	GNU General Public License for more details.										  *
 *																						  *
 *	You should have received a copy of the GNU General Public License					  *
 *	along with The Chili DirectX Framework.  If not, see <http://www.gnu.org/licenses/>.  *
 ******************************************************************************************/
#include "MainWindow.h"
#include "Game.h"

Game::Game( MainWindow& wnd )
	:
	wnd( wnd ),
	gfx( wnd ),
	brd(gfx),
	snake({19, 14}),
    rng(std::random_device()() ),
    fruit(rng, brd, snake)
{
 
}

void Game::Go()
{
	gfx.BeginFrame();	
	UpdateModel();
	ComposeFrame();
	gfx.EndFrame();
}

void Game::UpdateModel()
{
    if (wnd.kbd.KeyIsPressed(VK_RETURN))
    {
        EnterIsPressed = true;
        GameIsOver = false;
        EnterIsPressed = true;
    }

    if (EnterIsPressed)
    {
        if (!GameIsOver)
        {
            if (wnd.kbd.KeyIsPressed(VK_UP))
            {
                delta = { 0, -1 };
            }
            if (wnd.kbd.KeyIsPressed(VK_DOWN))
            {
                delta = { 0, 1 };
            }
            else if (wnd.kbd.KeyIsPressed(VK_LEFT))
            {
                delta = { -1, 0 };
            }
            else if (wnd.kbd.KeyIsPressed(VK_RIGHT))
            {
                delta = { 1, 0 };
            }
            ++SnakeMoveCounter;
            while (wnd.kbd.KeyIsPressed(VK_CONTROL))
            {
                SnakeMovePeriod = 19;
            }
            if (SnakeMoveCounter >= SnakeMovePeriod)
            {
                SnakeMoveCounter = 0;
                const Location next = snake.GetNextHeadLocation(delta);
                if (!brd.IsInsideBoard(next) ||
                    snake.IsInTileExceptEnd(next))
                {
                    GameIsOver = true;
                }
                else
                {
                    bool eating = next == fruit.GetLocation();
                    if (eating)
                    {
                        snake.Grow();
                    }
                    snake.MoveBy(delta);
                    if (eating)
                    {
                        fruit.Respawn(rng, brd, snake);
                    }
                }
            }
        }
        if (GameIsOver)
        {
            
            if (wnd.kbd.KeyIsPressed(VK_RETURN))
            {
                Reset = true;
            }
            if (Reset)
            {
                SnakeMovePeriod = 20;
                snake.ResetSnake({ 19, 14 });
            }
        }
    }
}
       

      	


void Game::ComposeFrame()
{
    
    if (!EnterIsPressed)
    {
        SpriteCodex::DrawTitle(290, 200, gfx);
    }
    else if(EnterIsPressed)
    {
        snake.Draw(brd);
        fruit.Draw(brd);
    }
    if (GameIsOver)
    {
        SpriteCodex::DrawGameOver(350, 270, gfx);
    }
}
