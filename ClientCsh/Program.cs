using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Runtime.InteropServices;
using Lb3AutoSvrLib;

namespace ClientCsh
{
    internal class Program
    {
        static void Main(string[] args)
        {
            var obj = new MyMath();
            IMyMath myMath = obj as IMyMath;
            int res = myMath.Add(10, 20);
            Console.WriteLine(res);

            res = myMath.Sub(myMath.Param1, 20);
            Console.WriteLine(res);

            myMath.Param1 = 11;
            res = myMath.Sub(myMath.Param1, 20);
            Console.WriteLine(res);

            res = myMath.Sub(10, 20);
            Console.WriteLine(res);
            Console.ReadLine();

            // IVer interface
            IVer pIver = obj as IVer;
            Console.WriteLine(pIver.GetAuthor("TTTT"));
            Console.ReadLine();

            Marshal.ReleaseComObject(obj);
        }
    }
}
