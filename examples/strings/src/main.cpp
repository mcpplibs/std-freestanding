import mcpplibs.riscv_virt_rt;
import mcpplibs.std.freestanding;

extern "C" int main() {
    std::string text = "a string that is too long to lie within its own object";
    text += ", and " + std::to_string(text.size()) + " bytes";
    board::printf("%s\n", text.c_str());

    std::weak_ptr<std::string> seen;
    {
        const auto one = std::make_shared<std::string>("shared");
        seen = one;
        const auto other = seen.lock();
        board::printf("%s by %d\n", other->c_str(), (int)one.use_count());
    }
    board::printf("%s\n", seen.expired() ? "gone" : "still there");
    return 0;
}
