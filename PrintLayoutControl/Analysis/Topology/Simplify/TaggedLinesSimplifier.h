#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Simplify { ref class LineSegmentIndex; } } } }

using namespace System;
using namespace System::Collections;
using namespace System::Text;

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
				/// Simplifies a collection of TaggedLineStrings, preserving topology
				/// (in the sense that no new intersections are introduced).
				/// </summary>
				public ref class TaggedLinesSimplifier
				{
				private:
					LineSegmentIndex ^inputIndex = gcnew LineSegmentIndex();
					LineSegmentIndex ^outputIndex = gcnew LineSegmentIndex();
					double distanceTolerance = 0.0;

					/// <summary>
					/// 
					/// </summary>
				public:
					TaggedLinesSimplifier();

					/// <summary>
					/// Gets/Sets the distance tolerance for the simplification.
					/// Points closer than this tolerance to a simplified segment may
					/// be removed.
					/// </summary>        
					property double DistanceTolerance
					{
						virtual double get();
						virtual void set(double value);
					}

					/// <summary>
					/// Simplify a collection of <c>TaggedLineString</c>s.
					/// </summary>
					/// <param name="taggedLines">The collection of lines to simplify.</param>
					virtual void Simplify(IList ^taggedLines);
				};
			}
		}
	}
}
