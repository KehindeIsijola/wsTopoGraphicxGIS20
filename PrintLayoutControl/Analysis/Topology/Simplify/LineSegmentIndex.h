#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Simplify { ref class TaggedLineString; } } } }

using namespace System;
using namespace System::Collections;
using namespace System::Text;

using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Index;
using namespace MapWindow::Analysis::Topology::Index::Quadtree;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Simplify
			{
				/// <summary>
				/// An index of LineSegments.
				/// </summary>
				public ref class LineSegmentIndex
				{
				private:
					Quadtree ^index = gcnew Quadtree();

					/// <summary>
					/// 
					/// </summary>
				public:
					LineSegmentIndex();

					/// <summary>
					/// 
					/// </summary>
					/// <param name="line"></param>
					virtual void Add(TaggedLineString ^line);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="seg"></param>
					virtual void Add(LineSegment ^seg);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="seg"></param>
					virtual void Remove(LineSegment ^seg);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="querySeg"></param>
					/// <returns></returns>
					virtual IList ^Query(LineSegment ^querySeg);
				};

				/// <summary>
				/// ItemVisitor subclass to reduce volume of query results.
				/// </summary>
				public ref class LineSegmentVisitor : IItemVisitor
				{
					// MD - only seems to make about a 10% difference in overall time.
				private:
					LineSegment ^querySeg;
					ArrayList ^items = gcnew ArrayList();

					/// <summary>
					/// 
					/// </summary>
					/// <param name="querySeg"></param>
				public:
					LineSegmentVisitor(LineSegment ^querySeg);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="item"></param>
					virtual void VisitItem(Object ^item);

					/// <summary>
					/// 
					/// </summary>
					property ArrayList ^Items
					{
						virtual ArrayList ^get();
					}
				};
			}
		}
	}
}
