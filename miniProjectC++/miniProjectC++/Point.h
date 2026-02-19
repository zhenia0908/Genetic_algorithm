#ifndef POINT_H
#define POINT_H

#include<iostream>
#include <cmath>
#include <vector>

using namespace std;  
namespace NGroupingChallenge
{
	class CPoint
	{
	public:
		void vAddCoordinate(double dCoordinate);
		double dCalculateDistance(const CPoint& cOther) const;

		void printCoordinates() const {
			for (double coord : v_coordinates) {
				cout << coord << " ";
			}
			cout << endl;
		}

	private:
		const double d_WRONG_DISTANCE_VALUE = -1;

		vector<double> v_coordinates;
	};
}

#endif