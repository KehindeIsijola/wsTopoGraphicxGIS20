#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Simplify { ref class TaggedLinesSimplifier; } } } }

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::Geometries::Utilities;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Simplify
			{
				/// <summary>
				/// Simplifies a point, ensuring that
				/// the result is a valid point having the
				/// same dimension and number of components as the input.
				/// The simplification uses a maximum distance difference algorithm
				/// similar to the one used in the Douglas-Peucker algorithm.
				/// In particular, if the input is an areal point
				/// ( <c>Polygon</c> or <c>MultiPolygon</c> )
				/// The result has the same number of shells and holes (rings) as the input,
				/// in the same order
				/// The result rings touch at no more than the number of touching point in the input
				/// (although they may touch at fewer points).
				/// </summary>
				public ref class TopologyPreservingSimplifier
				{
					/// <summary>
					/// 
					/// </summary>
					/// <param name="geom"></param>
					/// <param name="distanceTolerance"></param>
					/// <returns></returns>
				public:
					static IGeometry ^Simplify(IGeometry ^geom, double distanceTolerance);

				private:
					initonly IGeometry ^_inputGeom;
					initonly TaggedLinesSimplifier ^_lineSimplifier = gcnew TaggedLinesSimplifier();
					IDictionary ^_lineStringMap;

					/// <summary>
					/// 
					/// </summary>
					/// <param name="inputGeom"></param>
				public:
					TopologyPreservingSimplifier(IGeometry ^inputGeom);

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
					/// <returns></returns>
					virtual IGeometry ^GetResultGeometry();

					/// <summary>
					/// 
					/// </summary>
				private:
					ref class LineStringTransformer : GeometryTransformer
					{
					private:
						initonly TopologyPreservingSimplifier ^_container;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="container"></param>
					public:
						LineStringTransformer(TopologyPreservingSimplifier ^container);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="coords"></param>
						/// <param name="parent"></param>
						/// <returns></returns>
					protected:
						virtual IList<Coordinate^> ^TransformCoordinates(IList<Coordinate^> ^coords, IGeometry ^parent) override;
					};

					/// <summary>
					/// 
					/// </summary>
				private:
					ref class LineStringMapBuilderFilter : IGeometryComponentFilter
					{
					private:
						initonly TopologyPreservingSimplifier ^_container;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="container"></param>
					public:
						LineStringMapBuilderFilter(TopologyPreservingSimplifier ^container);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="geom"></param>
						void Filter(IGeometry ^geom);
					};
				};
			}
		}
	}
}
