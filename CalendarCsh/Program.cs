using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Runtime.InteropServices;
using MSACAL;

namespace CalendarCsh
{
    internal class Program
    {
        static void Main(string[] args)
        {
            Console.WriteLine("Работа с календарём - вариант 6.");
            var cal = new MSACAL.Calendar();
            
            short year = cal.Year,
                month = cal.Month;


            Console.WriteLine("Получение Года и месяца: {0}.{1}", year, month);

            Console.WriteLine("Замена на 2011.11");
            cal.Year = 2011;
            cal.Month = 11;
            Console.WriteLine("Получение Года и месяца после смены: {0}.{1}", cal.Year, cal.Month);

            cal.Year = year;
            cal.Month = month;

            Console.ReadLine();
        }
    }
}
