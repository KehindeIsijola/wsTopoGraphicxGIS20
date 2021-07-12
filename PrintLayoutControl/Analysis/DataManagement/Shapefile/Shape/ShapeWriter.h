#pragma once

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::Diagnostics;
using namespace MapWindow::Geometries;
using namespace MapWindow::Data::IO;

using namespace MapWindow::Data;
using namespace MapWindow::Analysis::DataManagement::Shapefile::dBase;
using namespace MapWindow::Analysis::DataManagement::Shapefile;
using namespace MapWindow::Analysis::Logging;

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
					/// This class writes ESRI Shapefiles.
					/// </summary>
					public ref class ShapeWriter
					{
					private:
						IGeometryFactory ^geometryFactory = nullptr;

						/// <summary>
						/// Initializes a new instance of the <see cref="ShapefileWriter" /> class 
						/// using <see cref="GeometryFactory.Default" /> with a <see cref="PrecisionModels.Floating" /> precision.
						/// </summary>
					public:
						ShapeWriter();

						/// <summary>
						/// Initializes a new instance of the <see cref="ShapefileWriter" /> class
						/// with the given <see cref="GeometryFactory" />.
						/// </summary>
						/// <param name="geometryFactory"></param>
						ShapeWriter(IGeometryFactory ^geometryFactory);

						/// <summary>
						/// Writes an entire shapefile to disk in one call using a geometryCollection.
						/// </summary>
						/// <remarks>
						/// Assumes the type given for the first geometry is the same for all subsequent geometries.
						/// For example, is, if the first Geometry is a Multi-polygon/ Polygon, the subsequent geometies are
						/// Muli-polygon/ polygon and not lines or points.
						/// The dbase file for the corresponding shapefile contains one column called row. It contains 
						/// the row number.
						/// </remarks>
						/// <param name="filename">The filename to write to (minus the .shp extension).</param>
						/// <param name="geometryCollection">The GeometryCollection to write.</param>		
						virtual void Write(String ^filename, GeometryCollection ^geometryCollection);

						/// <summary>
						/// Writes the geometry information from the specified IFeatureLayer to the file
						/// </summary>
						/// <param name="filename">A filename</param>
						/// <param name="Layer">An IFeatureLayer to save</param>
						virtual void Write(String ^filename, IFeatureSet ^Layer);

						//    /// <summary>
						//    /// Writes the shapes to a shapefile from the BaseGeometries array.  This will open,
						//    /// close, and save the 
						//    /// </summary>
						//    /// <remarks>
						//    /// Assumes the type given for the first geometry is the same for all subsequent geometries.
						//    /// For example, is, if the first Geometry is a Multi-polygon/ Polygon, the subsequent geometies are
						//    /// Muli-polygon/ polygon and not lines or points.
						//    /// The dbase file for the corresponding shapefile contains one column called row. It contains 
						//    /// the row number.
						//    /// </remarks>
						//    /// <param name="filename">The filename to write to (minus the .shp extension).</param>
						//    /// <param name="featureLayer">The IFeatureLayer to write.</param>
						//    /// <exception cref="System.ArgumentNullException">The filename parameter cannot be null.</exception>
						//    /// <exception cref="System.ArgumentNullException">The BaseGeometries parameter cannot be null.</exception>
						//    public virtual void Write(string filename, IFeatureLayer featureLayer)
						//    {
						//        if (filename == null)
						//        {
						//            ArgumentNullException ex = new ArgumentNullException("The filename parameter cannot be null.");
						//            LogManager.Exception(ex);
						//            throw ex;
						//        }
						//        if (featureLayer == null)
						//        {
						//            ArgumentNullException ex = new ArgumentNullException("The featureLayer parameter cannot be null.");
						//            LogManager.Exception(ex);
						//            throw ex;
						//        }

						//        System.IO.FileStream shpStream = new System.IO.FileStream(filename + ".shp", System.IO.FileMode.Create);
						//        System.IO.FileStream shxStream = new System.IO.FileStream(filename + ".shx", System.IO.FileMode.Create);
						//        BigEndianBinaryWriter shpBinaryWriter = new BigEndianBinaryWriter(shpStream);
						//        BigEndianBinaryWriter shxBinaryWriter = new BigEndianBinaryWriter(shxStream);



						//        // assumes
						//        ShapeHandler handler = Shapefile.GetShapeHandler(featureLayer.ShapeGeometryType);

						//        IBasicGeometry body;
						//        int numShapes = featureLayer.Features.Count;
						//        // calc the length of the shp file, so it can put in the header.
						//        int shpLength = 50;

						//        for (int i = 0; i < numShapes; i++)
						//        {
						//            // TO DO: FIX THIS TO WORK WITH NEW FEATURES
						//           //  body = featureLayer.Features[i].Geometry
						//            shpLength += 4; // length of header in WORDS
						//            shpLength += handler.GetLength(body); // length of shape in WORDS
						//        }

						//        int shxLength = 50 + (4 * numShapes);

						//        // write the .shp header
						//        ShapefileHeader ShapeHeader = new ShapefileHeader();
						//        ShapeHeader.FileLength = shpLength;

						//        // get envelope in external coordinates

						//        IEnvelope bounds = ShapeHandler.GetEnvelopeExternal(new PrecisionModel(geometryFactory.PrecisionModel), env);
						//        ShapeHeader.Bounds = bounds;

						//        // assumes Geometry type of the first item will the same for all other items
						//        // in the collection.
						//        ShapeHeader.ShapeType = Shapefile.GetShapeType(geometryCollection.Geometries[0]);
						//        ShapeHeader.Write(shpBinaryWriter);

						//        // write the .shx header
						//        ShapefileHeader shxHeader = new ShapefileHeader();
						//        shxHeader.FileLength = shxLength;
						//        shxHeader.Bounds = ShapeHeader.Bounds;

						//        // assumes Geometry type of the first item will the same for all other items in the collection.
						//        shxHeader.ShapeType = Shapefile.GetShapeType(geometryCollection.Geometries[0]);
						//        shxHeader.Write(shxBinaryWriter);

						//        // write the individual records.
						//        int _pos = 50; // header length in WORDS
						//        for (int i = 0; i < numShapes; i++)
						//        {
						//            body = geometryCollection.Geometries[i];
						//            int recordLength = handler.GetLength(body);
						//            shpBinaryWriter.WriteIntBE(i + 1);
						//            shpBinaryWriter.WriteIntBE(recordLength);

						//            shxBinaryWriter.WriteIntBE(_pos);
						//            shxBinaryWriter.WriteIntBE(recordLength);

						//            _pos += 4; // length of header in WORDS
						//            handler.Write(body, shpBinaryWriter, geometryFactory);
						//            _pos += recordLength; // length of shape in WORDS
						//        }

						//        shxBinaryWriter.Flush();
						//        shxBinaryWriter.Close();
						//        shpBinaryWriter.Flush();
						//        shpBinaryWriter.Close();

						//        // WriteDummyDbf(filename + ".dbf", numShapes);	
						//    }

						//    /// <summary>
						//    /// 
						//    /// </summary>
						//    /// <param name="filename"></param>
						//    /// <param name="recordCount"></param>
						//    public static void WriteDummyDbf(string filename, int recordCount)
						//    {
						//        dBaseHeader dbfHeader = new dBaseHeader();

						//        dbfHeader.AddColumn("Description",'C',20,0);

						//        dBaseWriter dbfWriter = new dBaseWriter(filename);
						//        dbfWriter.Write(dbfHeader);
						//        for (int i=0; i < recordCount; i++)
						//        {
						//            ArrayList columnValues = new ArrayList();
						//            columnValues.Add((double)i);
						//            dbfWriter.Write(columnValues);
						//        }
						//        dbfWriter.Close();
						//    }
						//}
					};
				}
			}
		}
	}
}
