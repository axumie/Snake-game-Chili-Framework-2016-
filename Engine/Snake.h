#pragma once
#include "Board.h"

class Snake
{
private:
	class Segments
	{
	public:
		void InitHead(const Location& in_loc);
		void InitBody();
		void Follow(const Segments& next);
		void MoveBy(const Location& delta_loc);
		void Draw(Board& brd) const;
		const Location& GetLocation()const;
	private:
		Location loc;
		Color c;
	};
public:
	Snake(const Location& loc);
	void ResetSnake(const Location& loc);
	void MoveBy(const Location& delta_loc);
	Location GetNextHeadLocation(const Location& delta_loc) const;
	void Grow();
	void Draw(Board& brd) const;
	bool IsInTileExceptEnd(const Location& tale) const;
	bool IsInTile(const Location& tale) const;
private:
	static constexpr Color headColor = Colors::Green;
	static constexpr Color bodyColor = Colors::Green;
	static constexpr int nSegmentsMax = 100;
	Segments segments[nSegmentsMax];
	int nSegments = 1;
};