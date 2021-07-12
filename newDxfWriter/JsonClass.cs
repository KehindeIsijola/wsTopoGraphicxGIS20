using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
//using Newtonsoft.Json;

namespace newDxfWriter
{

    public class Rootobject
    {
        public User[] Users { get; set; }
        public User User { get; set; }
    }

    public class User
    {
        public string ComputerName { get; set; }
        public string UserOrg { get; set; }
        public string SourceURL { get; set; }
        public string Package { get; set; }
        public string Version { get; set; }
        public string DateInstalled { get; set; }
        public string RegUser { get; set; }
        public string InstalledKey { get; set; }
    }




}
