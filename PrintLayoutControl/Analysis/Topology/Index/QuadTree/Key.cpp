#include "Key.h"

namespace TopoGraphicxGIS
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{
				namespace Quadtree
				{

					int Key::ComputeQuadLevel(Geometries::Envelope ^env)
					{
						double dx = env->Width;
						double dy = env->Height;
						double dMax = dx > dy ? dx : dy;
						int level = DoubleBits::GetExponent(dMax) + 1;
						return level;
					}

					Key::Key(Geometries::Envelope ^itemEnv)
					{
						ComputeKey(itemEnv);
					}

					Coordinate ^Key::Point::get()
					{
						return pt;
					}

					int Key::Level::get()
					{
						return level;
					}

					Envelope ^Key::Envelope::get()
					{
						return env;
					}

					Coordinate ^Key::Centre::get()
					{
						return gcnew Coordinate((env->Minimum->X + env->Maximum->X) / 2, (env->Minimum->Y + env->Maximum->Y) / 2);
					}

					void Key::ComputeKey(Geometries::Envelope ^itemEnv)
					{
						level = ComputeQuadLevel(itemEnv);
						env = gcnew Geometries::Envelope();
						ComputeKey(level, itemEnv);
						// MD - would be nice to have a non-iterative form of this algorithm
						while (!env->Contains(env, itemEnv))
						{
							level += 1;
							ComputeKey(level, itemEnv);
						}
					}

					void Key::ComputeKey(int level, Geometries::Envelope ^itemEnv)
					{
						double quadSize = DoubleBits::PowerOf2(level);
						pt->X = Math::Floor(itemEnv->Minimum->X / quadSize) * quadSize;
						pt->Y = Math::Floor(itemEnv->Minimum->Y / quadSize) * quadSize;
						env = gcnew Geometries::Envelope(pt->X, pt->X + quadSize, pt->Y, pt->Y + quadSize);
					}
				}
			}
		}
	}
}
