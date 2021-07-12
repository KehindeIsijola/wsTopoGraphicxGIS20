#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Simplify { ref class TaggedLineSegment; } } } }

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Simplify
			{
				/// <summary>
				/// 
				/// </summary>
				public ref class TaggedLineString
				{
				private:
					initonly LineString ^_parentLine;
					array<TaggedLineSegment^> ^_segs;
					initonly IList ^_resultSegs = gcnew ArrayList();
					initonly int _minimumSize;

					/// <summary>
					/// 
					/// </summary>
					/// <param name="parentLine"></param>
				public:
					TaggedLineString(LineString ^parentLine);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="parentLine"></param>
					/// <param name="minimumSize"></param>
					TaggedLineString(LineString ^parentLine, int minimumSize);

					/// <summary>
					/// 
					/// </summary>
					property int MinimumSize
					{
						virtual int get();
					}

					/// <summary>
					/// 
					/// </summary>
					property LineString ^Parent
					{
						virtual LineString ^get();
					}

					/// <summary>
					/// 
					/// </summary>
					property IList<Coordinate^> ^ParentCoordinates
					{
						virtual IList<Coordinate^> ^get();
					}

					/// <summary>
					/// 
					/// </summary>
					property array<Coordinate^> ^ResultCoordinates
					{
						virtual array<Coordinate^> ^get();
					}

					/// <summary>
					/// 
					/// </summary>
					property int ResultSize
					{
						virtual int get();
					}

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <returns></returns>
					virtual TaggedLineSegment ^GetSegment(int i);

					/// <summary>
					/// 
					/// </summary>
				private:
					void Init();

					/// <summary>
					/// 
					/// </summary>
				public:
					property array<TaggedLineSegment^> ^Segments
					{
						virtual array<TaggedLineSegment^> ^get();
					}

					/// <summary>
					/// 
					/// </summary>
					/// <param name="seg"></param>
					virtual void AddToResult(LineSegment ^seg);

					/// <summary>
					/// 
					/// </summary>
					/// <returns></returns>
					virtual ILineString ^AsLineString();

					/// <summary>
					/// 
					/// </summary>
					/// <returns></returns>
					virtual ILinearRing ^AsLinearRing();

					/// <summary>
					/// 
					/// </summary>
					/// <param name="segs"></param>
					/// <returns></returns>
				private:
					static array<Coordinate^> ^ExtractCoordinates(IList ^segs);
				};
			}
		}
	}
}
