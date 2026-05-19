class EvenNumbers implements Runnable{
    public void run()
    {
        for(int i = 1; i<=20;i++)
        {
            if(i%2==0)
            {
                System.out.println(i);
            }
        }
    }
}

class OddNumbers implements Runnable{
    public void run()
    {
        for(int i = 1;i<=20;i++)
        {
            if(i%2!=0)
            {
                System.out.println(i);
            }
        }
    }
}



public class threads{
    public static void main(String[] args)
    {
        EvenNumbers even = new EvenNumbers();
        OddNumbers odd = new OddNumbers();

        Thread t1 = new Thread(even);
        Thread t2 = new Thread(odd);

        t1.start();
        t2.start();
    }
}