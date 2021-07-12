#include "Depth.h"
#include "Label.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace GeometriesGraph
	{

		int Depth::DepthAtLocation(Locations ^location)
		{
			if (location == Locations::Exterior)
			{
				return 0;
			}

			if (location == Locations::Interior)
			{
				return 1;
			}

			return Null;
		}

		Depth::Depth()
		{
			// initialize depth array to a sentinel value
			for (int i = 0; i < 2; i++)
			{
				for (int j = 0; j < 3; j++)
				{
					depth[i,j] = Null;
				}
			}
		}

		int Depth::GetDepth(int geomIndex, Positions posIndex)
		{
			return depth[geomIndex, safe_cast<int>(posIndex)];
		}

		void Depth::SetDepth(int geomIndex, Positions posIndex, int depthValue)
		{
			depth[geomIndex, safe_cast<int>(posIndex)] = depthValue;
		}

		int Depth::default::get(int geomIndex, Positions posIndex)
		{
			return GetDepth(geomIndex, posIndex);
		}

		void Depth::default::set(int geomIndex, Positions posIndex, int value)
		{
			SetDepth(geomIndex, posIndex, value);
		}

		Locations ^Depth::GetLocation(int geomIndex, Positions posIndex)
		{
			if (depth[geomIndex, safe_cast<int>(posIndex)] <= 0)
			{
				return Locations::Exterior;
			}
			return Locations::Interior;
		}

		void Depth::Add(int geomIndex, Positions posIndex, Locations ^location)
		{
			if (location == Locations::Interior)
			{
				depth[geomIndex, safe_cast<int>(posIndex)]++;
			}
		}

		bool Depth::IsNull()
		{
				for (int i = 0; i < 2; i++)
				{
					for (int j = 0; j < 3; j++)
					{
						if (depth[i,j] != Null)
						{
							return false;
						}
					}
				}
				return true;
		}

		bool Depth::IsNull(int geomIndex)
		{
			return depth[geomIndex,1] == Null;
		}

		bool Depth::IsNull(int geomIndex, Positions posIndex)
		{
			return depth[geomIndex,safe_cast<int>(posIndex)] == Null;
		}

		void Depth::Add(Label ^lbl)
		{
			for (int i = 0; i < 2; i++)
			{
				for (int j = 1; j < 3; j++)
				{
					Locations ^loc = lbl->GetLocation(i, safe_cast<Positions>(j));
					if (loc == Locations::Exterior || loc == Locations::Interior)
					{
						// initialize depth if it is null, otherwise add this location value
						if (IsNull(i, safe_cast<Positions>(j)))
						{
							 depth[i,j] = DepthAtLocation(loc);
						}
						else
						{
							depth[i,j] += DepthAtLocation(loc);
						}
					}
				}
			}
		}

		int Depth::GetDelta(int geomIndex)
		{
			return depth[geomIndex, safe_cast<int>(Positions::Right)] - depth[geomIndex, safe_cast<int>(Positions::Left)];
		}

		void Depth::Normalize()
		{
			for (int i = 0; i < 2; i++)
			{
				if (!IsNull(i))
				{
					int minDepth = depth[i,1];
					if (depth[i,2] < minDepth)
					{
					minDepth = depth[i,2];
					}

					if (minDepth < 0)
					{
						minDepth = 0;
					}
					for (int j = 1; j < 3; j++)
					{
						int newValue = 0;
						if (depth[i,j] > minDepth)
						{
							newValue = 1;
						}
						depth[i,j] = newValue;
					}
				}
			}
		}

		String ^Depth::ToString()
		{
			return "A: " + depth[0,1] + "," + depth[0,2] + " B: " + depth[1,1] + "," + depth[1,2];
		}
	}
}
