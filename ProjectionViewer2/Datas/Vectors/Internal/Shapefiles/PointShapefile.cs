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
// The Initial Developer of this Original Code is Ted Dunsford. Created in January, 2008.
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
    /// A shapefile class that handles the special case where the datatype is point
    /// </summary>
    public class PointShapefile:Shapefile
    {
        private readonly GeometryFactory _geometryFactory;
        
        /// <summary>
        /// Creates a new instance of a PointShapefile for in-ram handling only.
        /// </summary>
        public PointShapefile() : base(FeatureTypes.Point)
        {
            _geometryFactory = new GeometryFactory();
            Attributes = new AttributeTable();
            Header = new ShapefileHeader();
            Header.FileLength = 100;
            Header.ShapeType = ShapeTypes.Point;
         
        }

		/// <summary>
		/// Creates a new instance of a PointShapefile that is loaded from the supplied filename.
		/// </summary>
		/// <param name="filename">The string filename of the polygon shapefile to load</param>
		public PointShapefile(string filename): this()
		{
			Open(filename, null);
		}

        /// <summary>
        /// Opens a shapefile
        /// </summary>
        /// <param name="filename">The string filename of the point shapefile to load</param>
        /// <param name="progressHandler">Any valid implementation of the MapWindow.Main.IProgressHandler</param>
        public void Open(string filename, IProgressHandler progressHandler)
        {
            Filename = filename;
            Header = new ShapefileHeader(filename);
            CoordinateType = CoordinateTypes.Regular;
            if (Header.ShapeType == ShapeTypes.PointM)
            {
                CoordinateType = CoordinateTypes.M;
            }
            if (Header.ShapeType == ShapeTypes.PointZ)
            {
                CoordinateType = CoordinateTypes.Z;
            }
            base.Envelope = Header.ToEnvelope(); 
            Name = Path.GetFileNameWithoutExtension(filename);
            Attributes.Open(filename);
            FillPoints(filename, progressHandler);
            ReadProjection();
        }

 

        /// <summary>
        /// Obtains a typed list of ShapefilePoint structures with double values associated with the various coordinates.
        /// </summary>
        /// <param name="filename">A string filename</param>
        /// <param name="progressHandler">A progress indicator</param>
        private void FillPoints(string filename, IProgressHandler progressHandler)
        {
            Features = new FeatureList(this);
            Features.IncludeAttributes = false; // load these on demand later.

            // Check to ensure the filename is not null
            if (filename == null)
            {
                throw new NullReferenceException(MessageStrings.ArgumentNull_S.Replace("%S",filename));
            }

            if (File.Exists(filename) == false)
            {
                throw new FileNotFoundException(MessageStrings.FileNotFound_S.Replace("%S", filename));
            }

            // Reading the headers gives us an easier way to track the number of shapes and their overall length etc.
            List<ShapeHeader> shapeHeaders = ReadIndexFile(filename);

            // Get the basic header information.  
            ShapefileHeader header = new ShapefileHeader(filename);

            // Check to ensure that the filename is the correct shape type
            if (header.ShapeType != ShapeTypes.Point && header.ShapeType != ShapeTypes.PointM && header.ShapeType != ShapeTypes.PointZ)
            {
                throw new ApplicationException(MessageStrings.FileNotPoints_S.Replace("%S", filename));
            }

            // This will set up a reader so that we can read values in huge chunks, which is much faster than one value at a time.
            IO.BufferedBinaryReader bbReader = new IO.BufferedBinaryReader(filename, progressHandler);

            if (bbReader.FileLength == 100)
            {
                bbReader.Close();
                // the file is empty so we are done reading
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

                Feature feature = new Feature();
                Point pointGeometry = new Point(_geometryFactory);
                feature.RecordNumber = bbReader.ReadInt32(false);
                feature.ContentLength = bbReader.ReadInt32(false);
                feature.ShapeType = (ShapeTypes)bbReader.ReadInt32();
                if (feature.ShapeType == ShapeTypes.NullShape)
                {
                    feature.BasicGeometry = null;
                }
                else
                {
                    if (feature.ShapeType == ShapeTypes.Point ||
                        feature.ShapeType == ShapeTypes.PointM ||
                        feature.ShapeType == ShapeTypes.PointZ) // and not a Null shape
                    {
                        pointGeometry.X = bbReader.ReadDouble();
                        pointGeometry.Y = bbReader.ReadDouble();

                    }
                    if (feature.ShapeType == ShapeTypes.PointZ)
                    {
                        pointGeometry.Z = bbReader.ReadDouble();
                        pointGeometry.M = bbReader.ReadDouble();
                    }
                    if (feature.ShapeType == ShapeTypes.PointM)
                    {
                        pointGeometry.M = bbReader.ReadDouble();
                    }
                    feature.BasicGeometry = pointGeometry;
                }
                feature.ParentFeatureSet = this;
                Features.Add(feature);
            }

            bbReader.Dispose();
            Features.IncludeAttributes = true; // from this point on, any features that get added will also add a datarow to the data-table.
            
            
  
        }

     

        /// <summary>
        /// Saves the shapefile to a different filename, but still as a shapefile.  This method does not support saving to 
        /// any other file format.
        /// </summary>
        /// <param name="filename">The string filename to save as</param>
        /// <param name="overwrite">A boolean that is true if the file should be overwritten</param>
        public override void SaveAs(string filename, bool overwrite)
        {
            Filename = filename;
            //string indexFilename = System.IO.Path.ChangeExtension(filename, ".shx");
            //if (System.IO.File.Exists(filename) && filename != Filename && overwrite == false)
            //{
            //    if (System.Windows.Forms.MessageBox.Show("The file already exists.  Do you wish to overwrite it?","File Exists", System.Windows.Forms.MessageBoxButtons.YesNo) == System.Windows.Forms.DialogResult.No) return;
            //    System.IO.File.Delete(filename);
            //}
            //else if (System.IO.File.Exists(filename))
            //{
            //    System.IO.File.Delete(filename);
            //}
            //if (System.IO.File.Exists(indexFilename)) System.IO.File.Delete(indexFilename);
            string dir = Path.GetDirectoryName(filename);
            if (!Directory.Exists(dir))
            {
                if (MessageBox.Show("Directory " + dir + " does not exist.  Do you want to create it?", "Create Directory?", MessageBoxButtons.YesNo) != DialogResult.OK)
                    return;
                Directory.CreateDirectory(dir);
            }
            InvalidateEnvelope();
            Header.Xmin = Envelope.Minimum.X;
            Header.Xmax = Envelope.Maximum.X;
            Header.Ymin = Envelope.Minimum.Y;
            Header.Ymax = Envelope.Maximum.Y;
            if (CoordinateType == CoordinateTypes.Regular)
            {
                Header.ShapeType = ShapeTypes.Point;
            }
            if (CoordinateType == CoordinateTypes.M)
            {
                Header.ShapeType = ShapeTypes.PointM;
            }
            if (CoordinateType == CoordinateTypes.Z)
            {
                Header.ShapeType = ShapeTypes.PointZ;
            }
            if (Header.ShapeType == ShapeTypes.Point || Header.ShapeType == ShapeTypes.PointM)
            {
                // test to see if the coordinates have added z or m values in the first coordinate
                int numOrdinates = 2;
                if (Features.Count > 0)
                {
                    Coordinate c = Features[0].BasicGeometry.Coordinates[0];
                    numOrdinates = 2;
                    if (!double.IsNaN(c.Z)) numOrdinates = 3;
                }
                if (numOrdinates > 2)
                {
                    Header.ShapeType = ShapeTypes.PointZ;
                    Header.FileLength = 18 * Features.Count + 50;
                }
            } 
            if (Header.ShapeType == ShapeTypes.PointZ)
            {
                Header.Zmin = Envelope.Minimum.Z;
                Header.Zmax = Envelope.Maximum.Z;
            }
            
            if (Header.ShapeType == ShapeTypes.PointM || Header.ShapeType == ShapeTypes.PointZ)
            {
                Header.Mmin = Envelope.Minimum.M;
                Header.Mmax = Envelope.Maximum.M;
            }
            

            Header.ShxLength = Features.Count * 4 + 50;
            Header.SaveAs(filename);

            IO.BufferedBinaryWriter bbWriter = new IO.BufferedBinaryWriter(filename, null, Header.FileLength);
            IO.BufferedBinaryWriter indexWriter = new IO.BufferedBinaryWriter(Header.ShxFilename);
          
            int fid = 0;
            int len = 10;
            if(Header.ShapeType == ShapeTypes.PointM)len = 14;
            if(Header.ShapeType == ShapeTypes.PointZ)len = 18;
            foreach (IFeature f in Features)
            {
                Coordinate c = f.BasicGeometry.Coordinates[0];
                bbWriter.Write(fid+1, false);
                bbWriter.Write(len, false);
                indexWriter.Write(50 + fid * (len+4), false);
                indexWriter.Write(len, false);
                bbWriter.Write((int)Header.ShapeType);
                if (Header.ShapeType == ShapeTypes.NullShape)
                {
                    continue;
                }

                bbWriter.Write(c.X);
                bbWriter.Write(c.Y);
                if (Header.ShapeType == ShapeTypes.PointZ)
                {
                    bbWriter.Write(c.Z);
                }
                if (Header.ShapeType == ShapeTypes.PointM || Header.ShapeType == ShapeTypes.PointZ)
                {
                    bbWriter.Write(c.M);
                }
                fid++;
            }
            bbWriter.Close();
            indexWriter.Close();
            UpdateAttributes();
            
            
        }

        



    }
}
