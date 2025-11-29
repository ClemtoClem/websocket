#include "test.hpp"

#include "core/stdio.hpp"
#include "core/ptr.hpp"
#include "core/array.hpp"
#include "core/string.hpp"
#include "core/atomic.hpp"
#include "core/thread.hpp"
#include "core/pipe.hpp"
#include "core/semaphore.hpp"

using namespace core;

TEST(array, {
    stdio::cout() << "Create empty array:\n";
    array_t<s32> array0;
    EXPECT_TRUE(array0.empty());
    
    stdio::cout() << "Create array:\n";
    array_t<s32> array1(5);

    EXPECT_FALSE(array1.empty());
    EXPECT_EQ(array1.size(), 5);

    for (u64 i=0; i<array1.size(); i++) {
        array1[i] = static_cast<s32>(i*4);
    }

    EXPECT_EQ(array1[0], 0);
    EXPECT_EQ(array1[1], 4);
    EXPECT_EQ(array1[2], 8);
    EXPECT_EQ(array1[3], 12);
    EXPECT_EQ(array1[4], 16);

    stdio::cout() << "Copy array:\n";
    array_t<s32> array2(array1);

    EXPECT_EQ(array2.size(), 5);
    EXPECT_EQ(array2[0], 0);
    EXPECT_EQ(array2[1], 4);
    EXPECT_EQ(array2[2], 8);
    EXPECT_EQ(array2[3], 12);
    EXPECT_EQ(array2[4], 16);

    stdio::cout() << "Invert:\n";
    array2.invert();

    EXPECT_EQ(array2.size(), 5);
    EXPECT_EQ(array2[0], 16);
    EXPECT_EQ(array2[1], 12);
    EXPECT_EQ(array2[2], 8);
    EXPECT_EQ(array2[3], 4);
    EXPECT_EQ(array2[4], 0);

    stdio::cout() << "Fill with 2:\n";
    array2.fill(2);

    EXPECT_EQ(array2.size(), 5);
    EXPECT_EQ(array2[0], 2);
    EXPECT_EQ(array2[1], 2);
    EXPECT_EQ(array2[2], 2);
    EXPECT_EQ(array2[3], 2);
    EXPECT_EQ(array2[4], 2);

    array2.resize(10);
    EXPECT_EQ(array2.size(), 10);
})

TEST(string, {
    string_t s0 ("Initial string");

    // constructors used in the same order as described above:
    string_t s1("A character sequence");
    string_t s2(s0);
    string_t s3(s0, 8, 9);
    string_t s4 = "A second character";
    s4 += " sequence";
    string_t s5("Another character sequence", 12);
    string_t s6a(10, 'x');
    string_t s6b(10, 42);  // 42 is the ASCII code for '*'
    string_t s7;
    s7 = s6a + s6b;

    stdio::cout() << "s1: " << s1 << "\ns2: " << s2 << "\ns3: " << s3;
    stdio::cout() << "\ns4: " << s4 << "\ns5: " << s5 << "\ns6a: " << s6a;
    stdio::cout() << "\ns6b: " << s6b << "\ns7: " << s7 << "\n";
});

TEST(atomic, {
    atomic_t<s32> a(10);

    stdio::cout() << "Initial value: " << a.load() << "\n";
    EXPECT_EQ(a.load(), 10);

    stdio::cout() << "Store 20\n";
    a.store(20);
    EXPECT_EQ(a.load(), 20);

    stdio::cout() << "Exchange with 30\n";
    s32 old = a.exchange(30);
    EXPECT_EQ(old, 20);
    EXPECT_EQ(a.load(), 30);

    stdio::cout() << "Compare exchange: expect 40 (fail)\n";
    bool result = a.compare_exchange(40, 50);
    EXPECT_FALSE(result);
    EXPECT_EQ(a.load(), 30);

    stdio::cout() << "Compare exchange: expect 30 (success)\n";
    result = a.compare_exchange(30, 60);
    EXPECT_TRUE(result);
    EXPECT_EQ(a.load(), 60);

    stdio::cout() << "Fetch add 5\n";
    s32 val = a.fetch_add(5);
    EXPECT_EQ(val, 60);
    EXPECT_EQ(a.load(), 65);

    stdio::cout() << "Fetch sub 10\n";
    val = a.fetch_sub(10);
    EXPECT_EQ(val, 65);
    EXPECT_EQ(a.load(), 55);

    stdio::cout() << "Operator tests\n";
    ++a;
    EXPECT_EQ(a.load(), 56);

    --a;
    EXPECT_EQ(a.load(), 55);

    a += 5;
    EXPECT_EQ(a.load(), 60);

    a -= 10;
    EXPECT_EQ(a.load(), 50);

    a &= 0x3F;
    EXPECT_EQ(a.load(), (50 & 0x3F));

    a |= 0x10;
    EXPECT_EQ((a.load() & 0x10), 0x10);

    a ^= 0xF;
    EXPECT_EQ(a.load(), (((50 & 0x3F) | 0x10) ^ 0xF));
})

TEST(thread_pipe_semaphore, {
    core::pipe_t pipe;
    core::semaphore_t semaphore(0); // Initial count is 0

    string_t test_message = "Hello, Thread!";
    string_t buffer(50, '\0');

    EXPECT_EQ(buffer.size(), 50);

    // Thread writer
    core::thread_t writer([&pipe, &semaphore, test_message, TEST_REF_ARG]() {
        stdio::cout() << "Writer thread started\n";
        u64 written = pipe.write(test_message.ptr());
        stdio::cout() << "Writer thread wrote " << written << " bytes\n";

        pipe.close_writer();
        stdio::cout() << "Writer thread closed write end of pipe\n";

        semaphore.post(); // Signal that data is ready
    });

    // Thread reader
    core::thread_t reader([&pipe, &semaphore, &buffer, TEST_REF_ARG]() {
        stdio::cout() << "Reader thread started\n";
        semaphore.wait(); // Wait for data to be ready
        s64 read_bytes = 0, n;
        do {
            buffer.ptr().set_offset(read_bytes);
            n = pipe.read(buffer.ptr());
            if (n <= 0) break;
            read_bytes += n;
        } while(read_bytes < buffer.size());
        buffer.ptr().set_offset(0);
        buffer.verify_length();

        // Fermer l'extrémité de lecture après utilisation.
        pipe.close_reader();
        
        stdio::cout() << "Reader thread finished reading " << read_bytes << " bytes\n";
        EXPECT_EQ(read_bytes, buffer.length())
        EXPECT_EQ(buffer, "Hello, Thread!");
    });

    writer.join();
    reader.join();
})


TEST(multi_thread, {
    vector_t<thread_t> threads;
})

void test_all() {
    test_array();
    test_string();
    test_atomic();
    test_thread_pipe_semaphore();
}