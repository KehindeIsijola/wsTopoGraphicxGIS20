//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The core libraries for the MapWindow 6.0 project.
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is MapWindow
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in February, 2008.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using System;
using System.Collections.Generic;
using System.IO;
using System.Windows.Forms;
using MapWindow.Geometries;
using MapWindow.Main;
namespace MapWindow.Data
{
    /// <summary>
    /// A shapefile class that handles the special case where the vectors are lines
    /// </summary>
    public class LineShapefile: Shapefile
    {
        private readonly GeometryFactory _geometryFactory;

        /// <summary>
        /// Creates a new instance of a LineShapefile for in-ram handling only.
        /// </summary>
        public LineShapefile()
        {

            _geometryFactory = new GeometryFactory();
            Attributes = new AttributeTable();
            Header = new ShapefileHeader();
            Header.FileLength = 100;
            Header.ShapeType = ShapeTypes.PolyLine;
            FeatureType = FeatureTypes.Line;
        }

		/// <summary>
		/// Creates a new instance of a LineShapefile that is loaded from the supplied filename.
		/// </summary>
		/// <param name="filename">The string filename of the polygon shapefile to load</param>
		public LineShapefile(string filename) : this()
		{
			Open(filename, null);
		}

        /// <summary>
        /// Opens a shapefile
        /// </summary>
        /// <param name="filename">The string filename of the line shapefile to load</param>
        /// <param name="progressHandler">Any valid implementation of the MapWindow.Main.IProgressHandler</param>
        public void Open(string filename, IProgressHandler progressHandler)
        {
            Filename = filename;
            FeatureType = FeatureTypes.Line;
            Header = new ShapefileHeader(filename);
            CoordinateType = CoordinateTypes.Regular;
            if (Header.ShapeType == ShapeTypes.PolyLineM)
            {
                CoordinateType = CoordinateTypes.M;
            }
            if (Header.ShapeType == ShapeTypes.PolyLineZ)
            {
                CoordinateType = CoordinateTypes.Z;
            }
            base.Envelope = Header.ToEnvelope(); 
            Name = Path.GetFileNameWithoutExtension(filename);
            Attributes.Open(filename);
            FillLines(filename, progressHandler);
            ReadProjection();
        }

        // X Y Poly Lines
        // ---------------------------------------------------------
        // Position     Value               Type        Number      Byte Order
        // ---------------------------------------------------------
        // Byte 0       Record Number       Integer     1           Big
        // Byte 4       Content Length      Integer     1           Big
        // Byte 8       Shape Type 3        Integer     1           Little
        // Byte 12      Xmin                Double      1           Little
        // Byte 20      Ymin                Double      1           Little
        // Byte 28      Xmax                Double      1           Little
        // Byte 36      Ymax                Double      1           Little
        // Byte 44      NumParts            Integer     1           Little
        // Byte 48      NumPoints           Integer     1           Little
        // Byte 52      Parts               Integer     NumParts    Little
        // Byte X       Points              Point       NumPoints   Little


        // X Y M Poly Lines
        // ---------------------------------------------------------
        // Position     Value               Type        Number      Byte Order
        // ---------------------------------------------------------
        // Byte 0       Record Number       Integer     1           Big
        // Byte 4       Content Length      Integer     1           Big
        // Byte 8       Shape Type 23       Integer     1           Little
        // Byte 12      Box                 Double      4           Little
        // Byte 44      NumParts            Integer     1           Little
        // Byte 48      NumPoints           Integer     1           Little
        // Byte 52      Parts               Integer     NumParts    Little
        // Byte X       Points              Point       NumPoints   Little
        // Byte Y*      Mmin                Double      1           Little
        // Byte Y + 8*  Mmax                Double      1           Little
        // Byte Y + 16* Marray              Double      NumPoints   Little
       
       
        
        // X Y Z M Poly Lines
        // ---------------------------------------------------------
        // Position     Value               Type        Number  Byte Order
        // ---------------------------------------------------------
        // Byte 0       Record Number       Integer     1           Big
        // Byte 4       Content Length      Integer     1           Big       
        // Byte 8       Shape Type 13       Integer     1           Little
        // Byte 12      Box                 Double      4           Little
        // Byte 44      NumParts            Integer     1           Little
        // Byte 48      NumPoints           Integer     1           Little
        // Byte 52      Parts               Integer     NumParts    Little
        // Byte X       Points              Point       NumPoints   Little
        // Byte Y       Zmin                Double      1           Little
        // Byte Y + 8   Zmax                Double      1           Little
        // Byte Y + 16  Zarray              Double      NumPoints   Little
        // Byte Z*      Mmin                Double      1           Little
        // Byte Z+8*    Mmax                Double      1           Little
        // Byte Z+16*   Marray              Double      NumPoints   Little


        private void FillLines(string filename, IProgressHandler progressHandler)
        {
            Features = new FeatureList(this);
            Features.IncludeAttributes = false; // load these on demand later.

            // Check to ensure the filename is not null
            if (filename == null)
            {
                throw new NullReferenceException(MessageStrings.ArgumentNull_S.Replace("%S", filename));
            }

            if (File.Exists(filename) == false)
            {
                throw new FileNotFoundException(MessageStrings.FileNotFound_S.Replace("%S", filename));
            }

            // Get the basic header information.  
            ShapefileHeader header = new ShapefileHeader(filename);

            // Check to ensure that the filename is the correct shape type
            if (header.ShapeType != ShapeTypes.PolyLine &&
                 header.ShapeType != ShapeTypes.PolyLineM &&
                 header.ShapeType != ShapeTypes.PolyLineZ)
            {
                throw new ArgumentException(MessageStrings.FileNotLines_S.Replace("%S", filename));

            }

            // Reading the headers gives us an easier way to track the number of shapes and their overall length etc.
            List<ShapeHeader> shapeHeaders = ReadIndexFile(filename);


            // This will set up a reader so that we can read values in huge chunks, which is much faster than one value at a time.
            IO.BufferedBinaryReader bbReader = new IO.BufferedBinaryReader(filename, progressHandler);

            if (bbReader.FileLength == 100)
            {
                // We have reached the end of the file so we can close the file
                bbReader.Close();
                return;
            }

            // Skip the shapefile header by skipping the first 100 bytes in the shapefile
            bbReader.Seek(100, SeekOrigin.Begin);

            int numShapes = shapeHeaders.Count;
            
            for (int shp = 0; shp < numShapes; shp++)
            {


                // Read from the index file because some deleted records
                // might still exist in the .shp file.
                long offset = (shapeHeaders[shp].ByteOffset);
                bbReader.Seek(offset, SeekOrigin.Begin);

                                                                       // Position     Value               Type        Number      Byte Order
                Feature feature = new Feature();                      //-------------------------------------------------------------------- 



                feature.RecordNumber = bbReader.ReadInt32(false);     // Byte 0       Record Number       Integer     1           Big
                feature.ContentLength = bbReader.ReadInt32(false);    // Byte 4       Content Length      Integer     1           Big
                feature.ShapeType = (ShapeTypes)bbReader.ReadInt32(); // Byte 8       Shape Type          Integer     1           Little
                if (feature.ShapeType == ShapeTypes.NullShape)
                {
                    feature.BasicGeometry = null;
                    feature.ParentFeatureSet = this;
                    Features.Add(feature);
                    continue;
                }


                double xMin = bbReader.ReadDouble();                  // Byte 12      Xmin                Double      1           Little
                double yMin = bbReader.ReadDouble();                  // Byte 20      Ymin                Double      1           Little
                double xMax = bbReader.ReadDouble();                  // Byte 28      Xmax                Double      1           Little
                double yMax = bbReader.ReadDouble();                  // Byte 36      Ymax                Double      1           Little
                double mMin;
                double mMax;
                feature.NumParts = bbReader.ReadInt32();              // Byte 44      NumParts            Integer     1           Little
                //feature.NumPoints = bbReader.ReadInt32();             // Byte 48      NumPoints           Integer     1           Little
                

                int numPoints = bbReader.ReadInt32();

                
                if (feature.ShapeType == ShapeTypes.PolyLine)
                {
                    feature.Envelope = new Envelope(new[] { xMin, xMax, yMin, yMax });
                }
                // Create an envelope from the extents box in the file.
               

                
                int[] parts = bbReader.ReadIntegers(feature.NumParts);
                
                // Next is an array of size NumParts integers, showing part indices.
                // NullShapes will simply have 0 parts and read nothing here.
                
                
                // Next, each point is listed in an array of doubles for the XY values.
                // NullShapes will simply have 0 points and read nothing here.
                Coordinate[] points = new Coordinate[numPoints];

                double[] coordVals = bbReader.ReadDoubles(numPoints * 2);


                for (int point = 0; point < numPoints; point++)
                {
                    if (header.ShapeType == ShapeTypes.PolyLine || header.ShapeType == ShapeTypes.PolyLineM)
                    {
                        points[point] = new Coordinate(coordVals[point * 2], coordVals[point * 2 + 1]);
                    }
                    if (header.ShapeType == ShapeTypes.PolyLineZ)
                    {
                        points[point] = new Coordinate();
                        points[point].X = coordVals[point * 2];
                        points[point].Y = coordVals[point * 2 + 1];
                    }
                }

                if (header.ShapeType == ShapeTypes.PolyLineM)
                {
                    // These are listed as "optional" but there isn't a good indicator of how to determine if they were added.
                    // To handle the "optional" M values, check the contentLength for the feature.
                    // The content length does not include the 8-byte record header and is listed in 16-bit words.
                    if (feature.ContentLength * 2 > 44 + 4 * feature.NumParts + 16 * numPoints)
                    {
                        mMin = bbReader.ReadDouble();
                        mMax = bbReader.ReadDouble();
                        feature.Envelope = new Envelope(new[]{xMin, xMax, yMin, yMax}, mMin, mMax);
                        
                        double[] mVals = bbReader.ReadDoubles(numPoints);
                        for (int point = 0; point < numPoints; point++)
                        {
                            // Every part has a "starting" part index.
                            // There is always at least one part.
                            points[point].M = mVals[point];
                        }
                    }
                }
                if (header.ShapeType == ShapeTypes.PolyLineZ)
                {
                    bool hasM = feature.ContentLength * 2 > 60 + 4 * feature.NumParts + 24 * numPoints;
                    double zMin = bbReader.ReadDouble();
                    double zMax = bbReader.ReadDouble();
                    if (hasM == false)
                    {
                        feature.Envelope = new Envelope(new[] { xMin, xMax, yMin, yMax, zMin, zMax });
                    }
                    // For Z shapefiles, the Z part is not optional.
                    double[] zVals = bbReader.ReadDoubles(numPoints);
                    for (int point = 0; point < numPoints; point++)
                    {
                        // Every part has a "starting" part index.
                        // There is always at least one part.
                        points[point].Z = zVals[point];
                    }


                    // These are listed as "optional" but there isn't a good indicator of how to determine if they were added.
                    // To handle the "optional" M values, check the contentLength for the feature.
                    // The content length does not include the 8-byte record header and is listed in 16-bit words.
                    if (hasM)
                    {
                        mMin = bbReader.ReadDouble();
                        mMax = bbReader.ReadDouble();
                        feature.Envelope = new Envelope(new[] { xMin, xMax, yMin, yMax, zMin, zMax }, mMin, mMax);
                        
                        double[] mVals = bbReader.ReadDoubles(numPoints);
                        for (int point = 0; point < numPoints; point++)
                        {
                            // Every part has a "starting" part index.
                            // There is always at least one part.
                            points[point].M = mVals[point];
                        }
                    }
                }
               

                // Now that we have read all the values, create the geometries from the points and parts arrays.
                LineString[] list = new LineString[feature.NumParts];
                for (int part = 0; part < feature.NumParts; part++)
                {
                    int endIndex = numPoints;
                    int startIndex = parts[part];
                    if (part < feature.NumParts - 1) endIndex = parts[part + 1];
                    int count = endIndex - startIndex;
                    Coordinate[] partCoordinates = new Coordinate[count];
                    Array.Copy(points, startIndex, partCoordinates, 0, count);
                    list[part] = new LineString(partCoordinates, _geometryFactory);    
                }
                if (feature.NumParts > 1)
                {
                    MultiLineString mls = new MultiLineString(list, _geometryFactory);
                    feature.BasicGeometry = mls;
                }
                else if (list.Length > 0)
                {
                    feature.BasicGeometry = list[0];
                }
                // feature.FID = feature.RecordNumber; FID is now dynamic
                feature.ParentFeatureSet = this;
                Features.Add(feature);
            }

            Features.IncludeAttributes = true; // from this point on, any features that get added will also add a datarow to the data-table.
            bbReader.Dispose();
        }

       

        /// <summary>
        /// Saves the file to a new location
        /// </summary>
        /// <param name="filename">The filename to save</param>
        /// <param name="overwrite">Boolean that specifies whether or not to overwrite the existing file</param>
        public override void SaveAs(string filename, bool overwrite)
        {
            Filename = filename;
            string dir = Path.GetDirectoryName(filename);
            if (!Directory.Exists(dir))
            {
                if (MessageBox.Show("Directory " + dir + " does not exist.  Do you want to create it?", "Create Directory?", MessageBoxButtons.YesNo) != DialogResult.OK)
                    return;
                Directory.CreateDirectory(dir);
            }
            if (File.Exists(filename) && filename != Filename && overwrite == false)
            {
                if (System.Windows.Forms.MessageBox.Show("The file already exists.  Do you wish to overwrite it?", "File Exists", System.Windows.Forms.MessageBoxButtons.YesNo) == System.Windows.Forms.DialogResult.No) return;
                File.Delete(filename);
            }
            InvalidateEnvelope();
            Header.Xmin = Envelope.Minimum.X;
            Header.Xmax = Envelope.Maximum.X;
            Header.Ymin = Envelope.Minimum.Y;
            Header.Ymax = Envelope.Maximum.Y;
            if (CoordinateType == CoordinateTypes.Regular)
            {
                Header.ShapeType = ShapeTypes.PolyLine;
            }
            if (CoordinateType == CoordinateTypes.M)
            {
                Header.ShapeType = ShapeTypes.PolyLineM;
            }
            if (CoordinateType == CoordinateTypes.Z)
            {
                Header.ShapeType = ShapeTypes.PolyLineZ;
            }
            if (Header.ShapeType == ShapeTypes.PolyLine || Header.ShapeType == ShapeTypes.PolyLineM)
            {
                int numOrdinates = 2;
                if(Features.Count > 0 && Features[0].Coordinates.Count > 0)
                {
                    if (!double.IsNaN(Features[0].Coordinates[0].Z)) numOrdinates = 3;
                }
                if (numOrdinates > 2)
                {
                    Header.ShapeType = ShapeTypes.PolyLineZ;
                }
            }
            if (Header.ShapeType == ShapeTypes.PolygonM || Header.ShapeType == ShapeTypes.PolygonZ)
            {
                Header.Mmin = Envelope.Minimum.M;
                Header.Mmax = Envelope.Maximum.M;
            }
            if (Header.ShapeType == ShapeTypes.PolygonZ)
            {
                Header.Zmin = Envelope.Minimum.Z;
                Header.Zmax = Envelope.Maximum.Z;
            }

            Header.ShxLength = Features.Count * 4 + 50;
            Header.SaveAs(filename);
            

            IO.BufferedBinaryWriter bbWriter = new IO.BufferedBinaryWriter(filename);
            IO.BufferedBinaryWriter indexWriter = new IO.BufferedBinaryWriter(Header.ShxFilename);
            int fid = 0;
            int offset = 50; // the shapefile header starts at 100 bytes, so the initial offset is 50 words
            int contentLength = 0;
            
            foreach (IFeature f in Features)
            {
                List<int> parts = new List<int>();
                offset += contentLength; // adding the previous content length from each loop calculates the word offset
                List<Coordinate> points = new List<Coordinate>();
                contentLength = 22;
                for (int iPart = 0; iPart < f.NumGeometries; iPart++)
                {
                    parts.Add(points.Count);
                    IBasicLineString bl = f.GetBasicGeometryN(iPart) as IBasicLineString;
                    if (bl == null) continue;
                    foreach (Coordinate coord in bl.Coordinates)
                    {
                        points.Add(coord);
                    }
                }
                contentLength += 2 * parts.Count;
                if (Header.ShapeType == ShapeTypes.PolyLine)
                {
                    contentLength += points.Count * 8; // x, y
                }
                if (Header.ShapeType == ShapeTypes.PolyLineM)
                {
                    contentLength += 8; // mmin mmax
                    contentLength += points.Count * 12; // x, y, m
                }
                if (Header.ShapeType == ShapeTypes.PolyLineZ)
                {
                    contentLength += 16; // mmin, mmax, zmin, zmax
                    contentLength += points.Count * 16; // x, y, z, m
                } 

                //                                              Index File
                //                                              ---------------------------------------------------------
                //                                              Position     Value               Type        Number      Byte Order
                //                                              ---------------------------------------------------------
                indexWriter.Write(offset, false);               // Byte 0     Offset             Integer     1           Big                 
                indexWriter.Write(contentLength, false);        // Byte 4     Content Length     Integer     1           Big

                //                                              X Y Poly Lines
                //                                              ---------------------------------------------------------
                //                                              Position     Value               Type        Number      Byte Order
                //                                              ---------------------------------------------------------
                bbWriter.Write(fid+1, false);                  // Byte 0       Record Number       Integer     1           Big
                bbWriter.Write(contentLength, false);        // Byte 4       Content Length      Integer     1           Big
                bbWriter.Write((int)Header.ShapeType);       // Byte 8       Shape Type 3        Integer     1           Little
                if (Header.ShapeType == ShapeTypes.NullShape)
                {
                    continue;
                }
                IEnvelope env = f.Envelope ?? new Envelope();
                bbWriter.Write(env.Minimum.X);             // Byte 12      Xmin                Double      1           Little
                bbWriter.Write(env.Minimum.Y);             // Byte 20      Ymin                Double      1           Little
                bbWriter.Write(env.Maximum.X);             // Byte 28      Xmax                Double      1           Little
                bbWriter.Write(env.Maximum.Y);             // Byte 36      Ymax                Double      1           Little
                bbWriter.Write(parts.Count);                 // Byte 44      NumParts            Integer     1           Little
                bbWriter.Write(points.Count);                // Byte 48      NumPoints           Integer     1           Little
                foreach (int iPart in parts)                 // Byte 52      Parts               Integer     NumParts    Little 
                {
                    bbWriter.Write(iPart);
                }

                double[] xyVals = new double[points.Count * 2];

                for(int ipoint = 0; ipoint < points.Count; ipoint++)      // Byte X       Points              Point       NumPoints   Little
                {
                    double[] c = points[ipoint].ToArray();
                    xyVals[ipoint * 2] = c[0];
                    xyVals[ipoint * 2 + 1] = c[1];
                }
                bbWriter.Write(xyVals);
                if (Header.ShapeType == ShapeTypes.PolyLineZ)
                {
                    if (f.Envelope != null)
                    {
                        bbWriter.Write(f.Envelope.Minimum.Z);
                        bbWriter.Write(f.Envelope.Maximum.Z);
                    }
                    double[] zVals = new double[points.Count];
                    for (int ipoint = 0; ipoint < points.Count; ipoint++)      // Byte X       Points              Point       NumPoints   Little
                    {
                        zVals[ipoint] = points[ipoint].Z;
                    }
                    bbWriter.Write(zVals);
                }

                if (Header.ShapeType == ShapeTypes.PolyLineM || Header.ShapeType == ShapeTypes.PolyLineZ)
                {
                    if(f.Envelope == null)
                    {
                        bbWriter.Write(0.0);
                        bbWriter.Write(0.0);
                    }
                    else
                    {
                        bbWriter.Write(f.Envelope.Minimum.M);
                        bbWriter.Write(f.Envelope.Maximum.M); 
                    }
                    
                    double[] mVals = new double[points.Count];
                    for (int ipoint = 0; ipoint < points.Count; ipoint++)      // Byte X       Points              Point       NumPoints   Little
                    {
                        mVals[ipoint] = points[ipoint].M;
                    }
                    bbWriter.Write(mVals);
                }
              
                fid++;
                offset += 4; // header bytes
            }

            bbWriter.Close();
            indexWriter.Close();

            offset += contentLength;
            //offset += 4;
            WriteFileLength(Filename, offset);
            WriteFileLength(Header.ShxFilename, 50 + fid * 4);
            UpdateAttributes();            
            
        }
    }
}
