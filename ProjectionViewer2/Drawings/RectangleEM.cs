//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from MapWindow.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/7/2009 5:56:39 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


using System.Drawing;

namespace MapWindow.Drawing
{


    /// <summary>
    /// RectangleEM
    /// </summary>
    public static class RectangleEM
    {
       
        #region Methods

        /// <summary>
        /// Calculates the intersection by casting the floating point values to integer values.
        /// </summary>
        /// <param name="self">This rectangle</param>
        /// <param name="other">The floating point rectangle to calculate against</param>
        /// <returns></returns>
        public static bool IntersectsWith(this Rectangle self, RectangleF other)
        {
            Rectangle temp = new Rectangle((int)other.X, (int)other.Y, (int)other.Width, (int)other.Height);
            return self.IntersectsWith(temp);
        }
       


        #endregion

        #region Properties



        #endregion



    }
}
