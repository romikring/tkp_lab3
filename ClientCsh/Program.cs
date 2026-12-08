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

            Console.WriteLine();

            double result = myMath.Fun61(10, 20);
            Console.WriteLine("Fun61(10, 20) = {0}", result);

            result = myMath.Fun62(18, 19, 25);
            Console.WriteLine("Fun62(18, 19, 25) = {0}", result);

            result = myMath.Fun63(3.33);
            Console.WriteLine("Fun63(3.33) = {0}", result);

            Console.ReadLine();

            // IVer interface
            IVer pIver = obj as IVer;
            Console.WriteLine(pIver.GetAuthor("Roman Habrusionok"));
            Console.ReadLine();

            Marshal.ReleaseComObject(obj);
        }
    }
}
