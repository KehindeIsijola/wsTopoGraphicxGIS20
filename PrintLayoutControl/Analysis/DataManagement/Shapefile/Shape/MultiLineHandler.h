#pragma once

#include "ShapeHandler.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace DataManagement { ref class BigEndianBinaryReader; } } }

using namespace System;
using namespace MapWindow::Geometries;
using namespace System::Linq;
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
					/// Converts a Shapefile multi-line to a OGIS LineString/MultiLineString.
					/// </summary>
					public ref class MultiLineHandler : ShapeHandler
					{
						/// <summary>
						/// Initializes a new instance of the MultiLineHandler class.
						/// </summary>
					public:
						MultiLineHandler();

						/// <summary>
						/// Returns the ShapeType the handler handles.
						/// </summary>
						property ShapeGeometryTypes ^ShapeType
						{
							virtual ShapeGeometryTypes ^get() override;
						}

						/// <summary>
						/// Reads a stream and converts the shapefile record to an equilivent geometry object.
						/// </summary>
						/// <param name="file">The stream to read.</param>
						/// <param name="geometryFactory">The geometry factory to use when making the object.</param>
						/// <returns>The Geometry object that represents the shape file record.</returns>
						virtual IGeometry ^Read(BigEndianBinaryReader ^file, IGeometryFactory ^geometryFactory) override;

						/// <summary>
						/// Writes to the given stream the equilivent shape file record given a Geometry object.
						/// </summary>
						/// <param name="geometry">The geometry object to write.</param>
						/// <param name="file">The stream to write to.</param>
						/// <param name="geometryFactory">The geometry factory to use.</param>
						virtual void Write(IBasicGeometry ^geometry, System::IO::BinaryWriter ^file, IGeometryFactory ^geometryFactory) override;


						/// <summary>
						/// Gets the length in bytes the Geometry will need when written as a shape file record.
						/// </summary>
						/// <param name="geometry">The Geometry object to use.</param>
						/// <returns>The length in bytes the Geometry will use when represented as a shape file record.</returns>
						virtual int GetLength(IBasicGeometry ^geometry) override;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="geometry"></param>
						/// <returns></returns>
					private:
						int GetNumParts(IGeometry ^geometry);
					};
				}
			}
		}
	}
}
