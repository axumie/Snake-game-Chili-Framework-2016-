#include "Snake.h"
#include <assert.h>

Snake::Snake(const Location& loc)
{
	ResetSnake(loc);
}

void Snake::ResetSnake(const Location& loc)
{
	segments[0].InitHead(loc);
	nSegments = 1;
}

void Snake::MoveBy(const Location& delta_loc)
{
	for (int i = nSegments - 1; i > 0; --i)
	{
		segments[i].Follow(segments[i - 1]);
	}
	segments[0].MoveBy(delta_loc);
}

Location Snake::GetNextHeadLocation(const Location& delta_loc) const
{
	Location l(segments[0].GetLocation());
	l.Add(delta_loc);
	return l;
}

void Snake::Grow()
{
	if (nSegments < nSegmentsMax)
	{
		segments[nSegments].InitBody();
		++nSegments;
	}
}

void Snake::Draw(Board& brd) const
{
	for (int i = 0; i < nSegments; ++i)
	{
		segments[i].Draw(brd);
	}
}

bool Snake::IsInTileExceptEnd(const Location& tale) const
{
	for (int i = 0; i < nSegments - 1; ++i)
	{
		if (segments[i].GetLocation() == tale)
		{
			return true;
		}
	}
	return false;
}

bool Snake::IsInTile(const Location& tale) const
{
	for (int i = 0; i < nSegments; ++i)
	{
		if (segments[i].GetLocation() == tale)
		{
			return true;
		}
	}
	return false;
}

void Snake::Segments::InitHead(const Location& in_loc)
{
	loc = in_loc;
	c = Snake::headColor;
}

void Snake::Segments::InitBody()
{
	c = Snake::bodyColor;
}

void Snake::Segments::Follow(const Segments& next)
{
	loc = next.loc;
}

void Snake::Segments::MoveBy(const Location& delta_loc)
{
	//assert(abs(delta_loc.x) + abs(delta_loc.y) == 1);
	loc.Add(delta_loc);
}

void Snake::Segments::Draw(Board& brd) const
{
	brd.DrawCell(loc, c);
}

const Location& Snake::Segments::GetLocation()const
{
	return loc;
}
