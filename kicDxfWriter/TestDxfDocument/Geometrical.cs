using System;
using System.Data;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Windows.Forms;
using System.Collections;
using System.IO;

namespace kicDxfDoc
{

    /// <summary>
    ///     The menu listener.
    /// </summary>
    public class angle
        {
         //   const double PI = 3.1415926535897932384626433832795;
            const double DEGREE_TO_RADIAN = (Math.PI / 180.0);
            const double RADIAN_TO_DEGREE = (180.0 / Math.PI);
            private int minute = 0;
            private int degree = 0;
            private double second = 0;
            private double radian = 0;

        /// <summary>
        /// 
        /// </summary>
            public int degreeValue = 0;
        /// <summary>
        /// 
        /// </summary>
            public int minuteValue = 0;
        /// <summary>
        /// 
        /// </summary>
            public double secondValue = 0;
        /// <summary>
        /// 
        /// </summary>
            public double radianValue = 0;
            string result;
           /*
            public int degree
            {
                get
                {
                    return degreeValue;
                }
                set
                {
                    degree = degreeValue;
                }
            }
            private int minuteValue = 0;
            public int minute
            {
                get
                {
                    return minuteValue;
                }
                set
                {
                    minute = minuteValue;
                }
            }
            public double second
            {
                get
                {
                    return secondValue;
                }
                set
                {
                    second = secondValue;
                }
            }

            public double radian
            {
                get
                {
                    return radianValue;
                }
                set
                {
                    radian = radianValue;
                }
            }
            */
        /// <summary>
        /// 
        /// </summary>
            public angle()
            {
                //
                // TODO: Add constructor logic here
                //
            }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="str"></param>
            public angle(string str)
            {
                atodms(str);

            }
        /// <summary>
        /// constructor with radian argument
        /// </summary>
        /// <param name="r"></param>
            public angle(double r)
            {
                result = Rtodms(r);
            } 

        /// <summary>
        /// 
        /// </summary>
        /// <param name="str"></param>
            public void atodms(string str)
            {
                //converts angle string in dms to radian and dms components

                string[] arr = str.Split(' ');
                degree = Convert.ToInt32(arr[0]);
                minute = Convert.ToInt32(arr[1]);
                second = Convert.ToDouble(arr[2]);
                radian = Convert.ToDouble(degree) + Convert.ToDouble(minute) / 60.0 + second / 3600.0;
                degreeValue = degree;
                minuteValue = minute;
                secondValue = second;
                radianValue = radian;
            }
        /// <summary>
        /// converts radians to dms as string
        /// </summary>
        /// <returns></returns>
        /// 

        public double Degrees => radian * RADIAN_TO_DEGREE;
        /// <summary>
        /// 
        /// </summary>
        public string Result => result;
        /// <summary>
        /// 
        /// </summary>
        /// <param name="rad"></param>
        /// <returns></returns>
        public string Rtodms(double rad)
            {

                R2dms(rad);
                
                result = degree.ToString("000°") + " " + minute.ToString("00") + "' " + second.ToString("00") + '"';
                return result;

            } 
        /// <summary>
        /// converts radians to dms as string
        /// </summary>
        /// <param name="rad"></param>
            private void R2dms(double rad)
            {

                double de, mi, r = rad;// duplicate
                r = r * RADIAN_TO_DEGREE;// convert to whole degree
                radian = rad;

                r = Math.Abs(r);// change to +ve
                de = Math.Truncate(r);

                mi = Math.Truncate((r - de) * 60.0);// rest part in radian convert to minutes

                second = (60.0 * ( (r - de) * 60.0 - mi) );// rest as second
                degree = Convert.ToInt16(de);
                minute = Convert.ToInt16(mi);

                if ((minute == 60) && (second == 0.0))
                {
                    degree++;
                    minute = 0;
                }


                if (minute >= 59.0)
                {
                    if (second >= 59.0)
                    {
                        second = 0.0;
                        minute = 0;
                        degree++;
                    }
                }
                else if (minute < 59.0)
                {
                    if (second > 59.0)
                    {
                        second = 0.0;
                        minute++;
                    }
                }

                degreeValue = degree;
                minuteValue = minute;
                secondValue = second;
                radianValue = radian;

            } 
        }
    /// <summary>
    ///  Geometry class definition
    /// </summary>
    public class Geometrical
        {
       //     const double PI = 3.1415926535897932384626433832795;
            const double DEGREE_TO_RADIAN = (Math.PI / 180.0);
            const double RADIAN_TO_DEGREE = (180.0 / Math.PI);
        /// <summary>
        ///  creates instance of geometry class.
        /// </summary>
        public Geometrical()
            {
            }
        /// <summary>
        ///  Compute Bearing angle points 1 to point2 
        ///  x1, y1 coordinates of point 1
        ///  x2, y2 coordinates of point2
        /// </summary>
        public double BearingFromXY(double x1, double y1, double x2, double y2)
            {
                //compute bearing from x1, y1, x2, y2
                double dx, dy, rd;
                dx = x2 - x1;
                dy = y2 - y1;
                rd = 0.0;

                if (dy > 0.0) // convert to wcb
                {
                    rd = Math.Atan(dx / dy);
                    if (dx == 0.0)
                        return 0.0;
                    else if (dx > 0.0)
                        return rd;
                    else if (dx < 0.0)
                        return 2.0 * Math.PI + rd;
                }
                else if (dy == 0.0)
                {
                    if (dx == 0.0)
                        return 0.0;
                    else if (dx > 0.0)
                        return 0.5 * Math.PI;
                    else if (dx < 0.0)
                        return 1.5 * Math.PI;
                }
                else // if(dy < 0.0)
                {
                    rd = Math.Atan(dx / dy);
                    if (dx == 0.0)
                        return Math.PI;
                    else if (dx > 0.0)
                        return Math.PI + rd;
                    else if (dx < 0.0)
                        return Math.PI + rd;
                }
                return 0;
            }
        /// <summary>
        ///  Computs Distance points 1 to point2 
        ///  x1, y1 coordinates of point 1
        ///  x2, y2 coordinates of point2
        /// </summary>
        public double DistanceFromXY(double x1, double y1, double x2, double y2)
            {
                return Math.Sqrt(Math.Pow(x2 - x1, 2.0) + Math.Pow(y2 - y1, 2.0));
            }
        /// <summary>
        ///  Compute Anticlockwise angle from points 1 to point2 
        ///  x1, y1 coordinates of point 1
        ///  x2, y2 coordinates of point2
        /// </summary>
        public double AntiClockwiseAngleFromXY(double x1, double y1, double x2, double y2)
            {
            //compute anticlockwise angle from x1, y1, x2, y2
            // x - azis zero, up is 90
            double dx, dy, rd;
            dx = x2 - x1;
            dy = y2 - y1;
            rd = 0.0;

            if (dy > 0.0) // convert to wcb
            {
                rd = Math.Tan(dy / dx);
                if (dx > 0.0)
                    return rd;
                else if (dx < 0.0)
                    return Math.PI + rd;
            }
            else if (dy == 0.0)
            {
                if (dx >= 0.0)
                    return 0.0;
                else if (dx < 0.0)
                    return Math.PI;
            }
            else // if(dy < 0.0)
            {
                rd = Math.Tan(dy / dx);
                if (dx > 0.0)
                    return rd;
                else if (dx < 0.0)
                    return rd - Math.PI;
            }
            return 0;
        }
        /// <summary>
        ///  Geometry class definition
        ///  dt datatable input
        ///  FroRow row from which to start 
        ///  ToRow row to end 
        ///  ycol y coordinate column index
        ///  xcol x coordinate column index
        /// </summary>
        public double Area(DataTable dt, int FroRow, int ToRow, int ycol, int xcol)
           {


            double area, a1, a2;
            DataTable dataTable = dt;
            DataRow row = dt.Rows[ToRow];
            DataRow row1 = dt.Rows[FroRow];

            a1 = Convert.ToDouble(row[xcol].ToString()) * Convert.ToDouble(row1[ycol].ToString());
            a2 = Convert.ToDouble(row[ycol].ToString()) * Convert.ToDouble(row1[xcol].ToString());

            area = (a1 - a2) / 2.0;
            for (int j = FroRow; j < ToRow; j++)
            {
                row = dt.Rows[j];
                row1 = dt.Rows[j+1];
                a1 = Convert.ToDouble(row[xcol].ToString()) * Convert.ToDouble(row1[ycol].ToString());
                a2 = Convert.ToDouble(row[ycol].ToString()) * Convert.ToDouble(row1[xcol].ToString());
                area += (a1 - a2) / 2.0;
            }
            return Math.Abs(area);
        }
   }

}