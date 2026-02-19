#include "Point.h"

using namespace NGroupingChallenge;

void CPoint::vAddCoordinate(double dCoordinate)//добавление точке координаты
{
	v_coordinates.push_back(dCoordinate);
}

double CPoint::dCalculateDistance(const CPoint& cOther) const //евклидово расстояние считает
{
	if (v_coordinates.empty() || v_coordinates.size() != cOther.v_coordinates.size())
	{
		return d_WRONG_DISTANCE_VALUE;
	}

	double d_squared_distance = 0;

	for (size_t i = 0; i < v_coordinates.size(); i++)
	{
		d_squared_distance += (v_coordinates[i] - cOther.v_coordinates[i]) * (v_coordinates[i] - cOther.v_coordinates[i]);
	}

	return sqrt(d_squared_distance);
}//Если размеры векторов точек не совпадают или одна из точек пустая, то выведется ошибка