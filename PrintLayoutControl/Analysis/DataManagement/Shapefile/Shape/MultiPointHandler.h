#pragma once

#include "ShapeHandler.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace DataManagement { ref class BigEndianBinaryReader; } } }

using namespace System;
using namespace System::Collections;
using namespace System::Diagnostics;

using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Geometries;

namespace MapWindow
{
	namespace Analysis
	{
		namespace DataManagement
		{
			namespace Shapefile
			{
				namespace Shape
				{
					/// <summary>
					/// Converts a Shapefile point to a OGIS Polygon.
					/// </summary>
					public ref class MultiPointHandler : ShapeHandler
					{
						/// <summary>
						/// Initializes a new instance of the MultiPointHandler class.
						/// </summary>
					public:
						MultiPointHandler();

						/// <summary>
						/// The ShapeType this handler handles.
						/// </summary>
						property ShapeGeometryTypes ^ShapeType
						{
							virtual ShapeGeometryTypes ^get() override;
						}

						/// <summary>
						/// Reads a stream and converts the shapefile record to an equilivant geometry object.
						/// </summary>
						/// <param name="file">The stream to read.</param>
						/// <param name="geometryFactory">The geometry factory to use when making the object.</param>
						/// <returns>The Geometry object that represents the shape file record.</returns>
						virtual IGeometry ^Read(BigEndianBinaryReader ^file, IGeometryFactory ^geometryFactory) override;

						/// <summary>
						/// Writes a Geometry to the given binary wirter.
						/// </summary>
						/// <param name="geometry">The geometry to write.</param>
						/// <param name="file">The file stream to write to.</param>
						/// <param name="geometryFactory">The geometry factory to use.</param>
						virtual void Write(IBasicGeometry ^geometry, System::IO::BinaryWriter ^file, IGeometryFactory ^geometryFactory) override;

						/// <summary>
						/// Gets the length of the shapefile record using the geometry passed in.
						/// </summary>
						/// <param name="geometry">The geometry to get the length for.</param>
						/// <returns>The length in bytes this geometry is going to use when written out as a shapefile record.</returns>
						virtual int GetLength(IBasicGeometry ^geometry) override;
					};
				}
			}
		}
	}
}
