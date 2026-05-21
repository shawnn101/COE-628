public class Main {

    public static void main(String[] args) {

        Semaphore sem = new Semaphore(1);
        long programStart = System.currentTimeMillis();

        Runnable task = () -> {
            long requestTime = System.currentTimeMillis();
            System.out.println(
                Thread.currentThread().getName()
                + " trying to enter at "
                + (requestTime - programStart) + " ms"
            );

            sem.down(); // lock

            long enteredTime = System.currentTimeMillis();
            System.out.println(
                Thread.currentThread().getName()
                + " LOCKED mutex at "
                + (enteredTime - programStart) + " ms"
                + " | waited "
                + (enteredTime - requestTime) + " ms"
            );

            try {
                Thread.sleep(2000); // critical section work
            } catch (InterruptedException e) {
                e.printStackTrace();
            }

            long leavingTime = System.currentTimeMillis();
            System.out.println(
                Thread.currentThread().getName()
                + " leaving critical section at "
                + (leavingTime - programStart) + " ms"
                + " | stayed inside for "
                + (leavingTime - enteredTime) + " ms"
            );

            sem.up(); // unlock

            long unlockTime = System.currentTimeMillis();
            System.out.println(
                Thread.currentThread().getName()
                + " UNLOCKED mutex at "
                + (unlockTime - programStart) + " ms"
                + " | total thread time "
                + (unlockTime - requestTime) + " ms"
            );
        };

        Thread t1 = new Thread(task, "Thread-1");
        Thread t2 = new Thread(task, "Thread-2");

        t1.start();
        t2.start();
    }
}

// Compile: javac *.java
// Run: java Main