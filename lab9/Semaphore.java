public class Semaphore{

    private int value;

    public Semaphore(int value) {
        this.value = value;
    }

    // V operation (release)
    public synchronized void up() {
        value++;        // increment available resources
        notify();       // wake up one waiting thread
    }

    // P operation (acquire)
    public synchronized void down() {
        while (value == 0) {   // no resources available
            try {
                wait();        // block the thread
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        }

        value--;   // take a resource
    }
}

