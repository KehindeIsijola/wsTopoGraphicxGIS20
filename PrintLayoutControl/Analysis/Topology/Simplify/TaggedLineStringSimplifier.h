#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Simplify { ref class LineSegmentIndex; } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Simplify { ref class TaggedLineString; } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Simplify { ref class TaggedLineSegment; } } } }

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Algorithm;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Simplify
			{
				/// <summary>
				/// Simplifies a TaggedLineString, preserving topology
				/// (in the sense that no new intersections are introduced).
				/// Uses the recursive D-P algorithm.
				/// </summary>
				public ref class TaggedLineStringSimplifier
				{
					// notice: modified for "safe" assembly in Sql 2005
					// Added readonly!
				private:
					static initonly LineIntersector ^Li = gcnew RobustLineIntersector();

					initonly LineSegmentIndex ^_inputIndex = gcnew LineSegmentIndex();
					initonly LineSegmentIndex ^_outputIndex = gcnew LineSegmentIndex();
					TaggedLineString ^_line;
					IList<Coordinate^> ^_linePts;
					double _distanceTolerance = 0;

					/// <summary>
					/// 
					/// </summary>
					/// <param name="inputIndex"></param>
					/// <param name="outputIndex"></param>
				public:
					TaggedLineStringSimplifier(LineSegmentIndex ^inputIndex, LineSegmentIndex ^outputIndex);

					/// <summary>
					/// 
					/// </summary>
					property double DistanceTolerance
					{
						virtual double get();
						virtual void set(double value);
					}

					/// <summary>
					/// 
					/// </summary>
					/// <param name="line"></param>
					virtual void Simplify(TaggedLineString ^line);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <param name="j"></param>
					/// <param name="depth"></param>
				private:
					void SimplifySection(int i, int j, int depth);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="pts"></param>
					/// <param name="i"></param>
					/// <param name="j"></param>
					/// <param name="maxDistance"></param>
					/// <returns></returns>
					static int FindFurthestPoint(IList<Coordinate^> ^pts, int i, int j, array<double> ^maxDistance);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="start"></param>
					/// <param name="end"></param>
					/// <returns></returns>
					LineSegment ^Flatten(int start, int end);


					/// <summary>
					/// 
					/// </summary>
					/// <param name="parentLine"></param>
					/// <param name="sectionIndex"></param>
					/// <param name="candidateSeg"></param>
					/// <returns></returns>
					bool HasBadIntersection(TaggedLineString ^parentLine, array<int> ^sectionIndex, LineSegment ^candidateSeg);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="candidateSeg"></param>
					/// <returns></returns>
					bool HasBadOutputIntersection(LineSegment ^candidateSeg);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="parentLine"></param>
					/// <param name="sectionIndex"></param>
					/// <param name="candidateSeg"></param>
					/// <returns></returns>
					bool HasBadInputIntersection(TaggedLineString ^parentLine, array<int> ^sectionIndex, LineSegment ^candidateSeg);

					/// <summary>
					/// Tests whether a segment is in a section of a TaggedLineString-
					/// </summary>
					/// <param name="line"></param>
					/// <param name="sectionIndex"></param>
					/// <param name="seg"></param>
					/// <returns></returns>
					static bool IsInLineSection(TaggedLineString ^line, array<int> ^sectionIndex, TaggedLineSegment ^seg);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="seg0"></param>
					/// <param name="seg1"></param>
					/// <returns></returns>
					static bool HasInteriorIntersection(LineSegment ^seg0, LineSegment ^seg1);

					/// <summary>
					/// Remove the segs in the section of the line.
					/// </summary>
					/// <param name="line"></param>
					/// <param name="start"></param>
					/// <param name="end"></param>
					void Remove(TaggedLineString ^line, int start, int end);
				};
			}
		}
	}
}
