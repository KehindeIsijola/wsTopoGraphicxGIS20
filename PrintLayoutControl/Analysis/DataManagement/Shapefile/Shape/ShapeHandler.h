#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace DataManagement { ref class BigEndianBinaryReader; } } }

using namespace System;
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
					/// Abstract class that defines the interfaces that other 'Shape' handlers must implement.
					/// </summary>
					public ref class ShapeHandler abstract
					{
						/// <summary>
						/// 
						/// </summary>
					public:
						ShapeHandler();

						/// <summary>
						/// Returns the ShapeType the handler handles.
						/// </summary>
						virtual property ShapeGeometryTypes ^ShapeType{ShapeGeometryTypes ^get() abstract;}

						/// <summary>
						/// Reads a stream and converts the shapefile record to an equilivent geometry object.
						/// </summary>
						/// <param name="file">The stream to read.</param>
						/// <param name="geometryFactory">The geometry factory to use when making the object.</param>
						/// <returns>The Geometry object that represents the shape file record.</returns>
						virtual IGeometry ^Read(BigEndianBinaryReader ^file, IGeometryFactory ^geometryFactory) abstract;

						/// <summary>
						/// Writes to the given stream the equilivent shape file record given a Geometry object.
						/// </summary>
						/// <param name="geometry">The geometry object to write.</param>
						/// <param name="file">The stream to write to.</param>
						/// <param name="geometryFactory">The geometry factory to use.</param>
						virtual void Write(IBasicGeometry ^geometry, System::IO::BinaryWriter ^file, IGeometryFactory ^geometryFactory) abstract;

						/// <summary>
						/// Gets the length in bytes the Geometry will need when written as a shape file record.
						/// </summary>
						/// <param name="geometry">The Geometry object to use.</param>
						/// <returns>The length in 16bit words the Geometry will use when represented as a shape file record.</returns>
						virtual int GetLength(IBasicGeometry ^geometry) abstract;

						/// <summary>
						/// Get Envelope in external coordinates.
						/// </summary>
						/// <param name="precisionModel"></param>
						/// <param name="envelope"></param>
						/// <returns></returns>
						static IEnvelope ^GetEnvelopeExternal(PrecisionModel ^precisionModel, IEnvelope ^envelope);
					};
				}
			}
		}
	}
}
