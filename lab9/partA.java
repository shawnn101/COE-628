// From Week6 - Figure 6.12

import java.util.concurrent.Semaphore;

public class partA {

    static final int N = 5;
    static Semaphore[] fork = new Semaphore[N];

    static class Philosopher extends Thread {
        private final int id;

        public Philosopher(int id) {
            this.id = id;
        }

        @Override
        public void run() {
            try {
                while (true) {
                    think();

                    // wait
                    fork[id].acquire();
                    System.out.println("Philosopher " + id + " picked up fork " + id);

                    fork[(id + 1) % N].acquire();
                    System.out.println("Philosopher " + id + " picked up fork " + ((id + 1) % N));

                    eat();

                    //signal
                    fork[(id + 1) % N].release();
                    fork[id].release();

                    System.out.println("Philosopher " + id + " released both forks");
                    break; // one dinner for testing
                }
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        }

        private void think() throws InterruptedException {
            System.out.println("Philosopher " + id + " is thinking");
            Thread.sleep(200);
        }

        private void eat() throws InterruptedException {
            System.out.println("Philosopher " + id + " is eating");
            Thread.sleep(200);
        }
    }
    // main
    public static void main(String[] args) {
        for (int i = 0; i < N; i++) {
            fork[i] = new Semaphore(1);
        }

        Philosopher[] philosophers = new Philosopher[N];
        for (int i = 0; i < N; i++) {
            philosophers[i] = new Philosopher(i);
            philosophers[i].start();
        }
    }
}