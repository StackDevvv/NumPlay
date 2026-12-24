/* Host smoke tests for the experimental 1.18 cave-density prototype.
 * Build manually with:
 *   cc -std=c11 -Wall -Wextra -I src tests/gen/t_gen118.c src/gen118.c -lm -o /tmp/t_gen118
 */
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include "../../src/gen118.h"

int main(void) {
  const uint32_t seed = 0x1234abcdu;
  const int samples[][3] = {
    {0, -56, 0}, {128, -32, -64}, {-512, 24, 256},
    {1024, 96, -1024}, {7, 180, 9}, {200, 280, 200}
  };
  for (unsigned i = 0; i < sizeof samples / sizeof samples[0]; ++i) {
    int x=samples[i][0], y=samples[i][1], z=samples[i][2];
    float a=gen118_cave_mask(x,y,z,seed);
    float b=gen118_cave_mask(x,y,z,seed);
    assert(isfinite(a));
    assert(a >= 0.0f);
    assert(a == b); /* deterministic for a fixed seed and coordinate */
  }
  assert(gen118_cave_mask(0,-64,0,seed) == 0.0f);
  assert(gen118_cave_mask(0,320,0,seed) == 0.0f);
  return 0;
}
