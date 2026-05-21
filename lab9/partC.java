public class partC {

    static final int N = 4; // matches appendix style better
    static Semaphore[] fork = new Semaphore[N];
    static int completed = 0;
    static final Object lock = new Object();

    static class Philosopher extends Thread {
        private final int id;

        public Philosopher(int id) {
            this.id = id;
        }

        @Override
        public void run() {
            int left = id;
            int right = (id + 1) % N;

            think();

            // last philosopher picks right fork first
            if (id == N - 1) {
                takeFork(right);
                takeFork(left);
                eat();
                releaseFork(left);
                releaseFork(right);
            } else {
                takeFork(left);
                takeFork(right);
                eat();
                releaseFork(right);
                releaseFork(left);
            }

            synchronized (lock) {
                completed++;
                System.out.println("Philosopher " + (id + 1) + " completed his dinner");
                System.out.println("Till now num of philosophers completed dinner are " + completed);
            }
        }

        private void think() {
            try {
                Thread.sleep(150);
            } catch (InterruptedException e) {
                Thread.currentThread().interrupt();
            }
        }

        private void takeFork(int forkNum) {
            fork[forkNum].down();
            System.out.println("Fork " + (forkNum + 1) + " taken by Philosopher " + (id + 1));
        }

        private void releaseFork(int forkNum) {
            fork[forkNum].up();
        }

        private void eat() {
            try {
                Thread.sleep(200);
            } catch (InterruptedException e) {
                Thread.currentThread().interrupt();
            }

            if (id == N - 1) {
                System.out.println("Philosopher " + (id + 1) + " released fork " + (id + 1)
                        + " and fork " + (((id + 1) % N) + 1));
            } else {
                System.out.println("Philosopher " + (id + 1) + " released fork " + (id + 2)
                        + " and fork " + (id + 1));
            }
        }
    }

    public static void main(String[] args) {
        for (int i = 0; i < N; i++) {
            fork[i] = new Semaphore(1);
        }

        Philosopher[] philosophers = new Philosopher[N];
        for (int i = 0; i < N; i++) {
            philosophers[i] = new Philosopher(i);
            philosophers[i].start();
        }

        for (int i = 0; i < N; i++) {
            try {
                philosophers[i].join();
            } catch (InterruptedException e) {
                Thread.currentThread().interrupt();
            }
        }

        System.out.println("All philosophers are done.");
    }
}

// Compile: javac *.java
// Run: java partC